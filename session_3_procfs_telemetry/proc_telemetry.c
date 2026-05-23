#include <linux/atomic.h>
#include <linux/init.h>
#include <linux/jiffies.h>
#include <linux/module.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>

#define PROC_NAME "ai_kernel_telemetry"

static atomic64_t read_count = ATOMIC64_INIT(0);
static struct proc_dir_entry *proc_entry;

static int telemetry_show(struct seq_file *m, void *v)
{
	u64 reads = atomic64_inc_return(&read_count);

	seq_printf(m, "reads=%llu\n", reads);
	seq_printf(m, "jiffies=%lu\n", jiffies);
	seq_printf(m, "hz=%d\n", HZ);
	return 0;
}

static int telemetry_open(struct inode *inode, struct file *file)
{
	return single_open(file, telemetry_show, NULL);
}

static const struct proc_ops telemetry_ops = {
	.proc_open = telemetry_open,
	.proc_read = seq_read,
	.proc_lseek = seq_lseek,
	.proc_release = single_release,
};

static int __init proc_telemetry_init(void)
{
	proc_entry = proc_create(PROC_NAME, 0444, NULL, &telemetry_ops);
	if (!proc_entry)
		return -ENOMEM;

	pr_info("proc_telemetry: created /proc/%s\n", PROC_NAME);
	return 0;
}

static void __exit proc_telemetry_exit(void)
{
	proc_remove(proc_entry);
	pr_info("proc_telemetry: removed /proc/%s\n", PROC_NAME);
}

module_init(proc_telemetry_init);
module_exit(proc_telemetry_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Programming Curriculum");
MODULE_DESCRIPTION("Session 3 procfs telemetry example");

