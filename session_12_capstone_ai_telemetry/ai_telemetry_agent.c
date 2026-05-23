#include <linux/atomic.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/fs.h>
#include <linux/hrtimer.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/spinlock.h>
#include <linux/string.h>
#include <linux/uaccess.h>
#include <linux/version.h>

#define DEVICE_NAME "ai_telemetry"
#define CLASS_NAME "ai_kernel"
#define PROC_NAME "ai_telemetry_status"
#define LABEL_SIZE 64

#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 4, 0)
#define AI_CLASS_CREATE(name) class_create(name)
#else
#define AI_CLASS_CREATE(name) class_create(THIS_MODULE, name)
#endif

struct telemetry_state {
	spinlock_t lock;
	char workload_label[LABEL_SIZE];
	u64 synthetic_latency_us;
	u64 max_latency_us;
};

static struct telemetry_state state = {
	.lock = __SPIN_LOCK_UNLOCKED(state.lock),
	.workload_label = "unset",
};

static dev_t dev_number;
static struct cdev telemetry_cdev;
static struct class *telemetry_class;
static struct proc_dir_entry *proc_entry;
static struct hrtimer sample_timer;
static atomic64_t sample_count = ATOMIC64_INIT(0);

static unsigned int sample_period_ms = 500;
module_param(sample_period_ms, uint, 0444);
MODULE_PARM_DESC(sample_period_ms, "Synthetic telemetry sample period");

static enum hrtimer_restart sample_timer_fn(struct hrtimer *timer)
{
	u64 sample = atomic64_inc_return(&sample_count);
	u64 latency = 100 + ((sample * 37) % 900);
	unsigned long flags;

	spin_lock_irqsave(&state.lock, flags);
	state.synthetic_latency_us = latency;
	if (latency > state.max_latency_us)
		state.max_latency_us = latency;
	spin_unlock_irqrestore(&state.lock, flags);

	hrtimer_forward_now(timer, ms_to_ktime(sample_period_ms));
	return HRTIMER_RESTART;
}

static int status_show(struct seq_file *m, void *v)
{
	char label[LABEL_SIZE];
	u64 latency;
	u64 max_latency;
	unsigned long flags;

	spin_lock_irqsave(&state.lock, flags);
	strscpy(label, state.workload_label, sizeof(label));
	latency = state.synthetic_latency_us;
	max_latency = state.max_latency_us;
	spin_unlock_irqrestore(&state.lock, flags);

	seq_printf(m, "workload_label=%s\n", label);
	seq_printf(m, "samples=%lld\n", atomic64_read(&sample_count));
	seq_printf(m, "synthetic_latency_us=%llu\n", latency);
	seq_printf(m, "max_latency_us=%llu\n", max_latency);
	return 0;
}

static int status_open(struct inode *inode, struct file *file)
{
	return single_open(file, status_show, NULL);
}

static const struct proc_ops status_ops = {
	.proc_open = status_open,
	.proc_read = seq_read,
	.proc_lseek = seq_lseek,
	.proc_release = single_release,
};

static ssize_t telemetry_read(struct file *file, char __user *buf,
			      size_t count, loff_t *ppos)
{
	char snapshot[LABEL_SIZE + 32];
	char label[LABEL_SIZE];
	unsigned long flags;
	int len;

	spin_lock_irqsave(&state.lock, flags);
	strscpy(label, state.workload_label, sizeof(label));
	spin_unlock_irqrestore(&state.lock, flags);

	len = scnprintf(snapshot, sizeof(snapshot), "%s\n", label);
	return simple_read_from_buffer(buf, count, ppos, snapshot, len);
}

static ssize_t telemetry_write(struct file *file, const char __user *buf,
			       size_t count, loff_t *ppos)
{
	char tmp[LABEL_SIZE];
	size_t len = min(count, sizeof(tmp) - 1);
	unsigned long flags;

	if (count > sizeof(tmp) - 1)
		return -E2BIG;

	if (copy_from_user(tmp, buf, len))
		return -EFAULT;

	tmp[len] = '\0';
	strim(tmp);

	spin_lock_irqsave(&state.lock, flags);
	strscpy(state.workload_label, tmp, sizeof(state.workload_label));
	spin_unlock_irqrestore(&state.lock, flags);

	return count;
}

static const struct file_operations telemetry_fops = {
	.owner = THIS_MODULE,
	.read = telemetry_read,
	.write = telemetry_write,
};

static int register_device(void)
{
	int ret;
	struct device *device;

	ret = alloc_chrdev_region(&dev_number, 0, 1, DEVICE_NAME);
	if (ret)
		return ret;

	cdev_init(&telemetry_cdev, &telemetry_fops);
	telemetry_cdev.owner = THIS_MODULE;

	ret = cdev_add(&telemetry_cdev, dev_number, 1);
	if (ret)
		goto unregister_region;

	telemetry_class = AI_CLASS_CREATE(CLASS_NAME);
	if (IS_ERR(telemetry_class)) {
		ret = PTR_ERR(telemetry_class);
		goto delete_cdev;
	}

	device = device_create(telemetry_class, NULL, dev_number, NULL,
			       DEVICE_NAME);
	if (IS_ERR(device)) {
		ret = PTR_ERR(device);
		goto destroy_class;
	}

	return 0;

destroy_class:
	class_destroy(telemetry_class);
delete_cdev:
	cdev_del(&telemetry_cdev);
unregister_region:
	unregister_chrdev_region(dev_number, 1);
	return ret;
}

static void unregister_device(void)
{
	device_destroy(telemetry_class, dev_number);
	class_destroy(telemetry_class);
	cdev_del(&telemetry_cdev);
	unregister_chrdev_region(dev_number, 1);
}

static int __init telemetry_init(void)
{
	int ret;

	if (sample_period_ms < 50 || sample_period_ms > 60000)
		return -EINVAL;

	ret = register_device();
	if (ret)
		return ret;

	proc_entry = proc_create(PROC_NAME, 0444, NULL, &status_ops);
	if (!proc_entry) {
		ret = -ENOMEM;
		goto unregister_chrdev;
	}

	hrtimer_init(&sample_timer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
	sample_timer.function = sample_timer_fn;
	hrtimer_start(&sample_timer, ms_to_ktime(sample_period_ms),
		      HRTIMER_MODE_REL);

	pr_info("ai_telemetry_agent: /dev/%s /proc/%s period_ms=%u\n",
		DEVICE_NAME, PROC_NAME, sample_period_ms);
	return 0;

unregister_chrdev:
	unregister_device();
	return ret;
}

static void __exit telemetry_exit(void)
{
	hrtimer_cancel(&sample_timer);
	proc_remove(proc_entry);
	unregister_device();
	pr_info("ai_telemetry_agent: unloaded samples=%lld\n",
		atomic64_read(&sample_count));
}

module_init(telemetry_init);
module_exit(telemetry_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Programming Curriculum");
MODULE_DESCRIPTION("Session 12 capstone AI telemetry agent");
