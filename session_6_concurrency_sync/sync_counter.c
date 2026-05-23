#include <linux/atomic.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/string.h>
#include <linux/uaccess.h>

#define PROC_NAME "ai_sync_counter"

static atomic64_t fast_counter = ATOMIC64_INIT(0);
static DEFINE_MUTEX(label_lock);
static char workload_label[64] = "unset";
static struct proc_dir_entry *proc_entry;

static int sync_show(struct seq_file *m, void *v)
{
	char label_snapshot[sizeof(workload_label)];

	mutex_lock(&label_lock);
	strscpy(label_snapshot, workload_label, sizeof(label_snapshot));
	mutex_unlock(&label_lock);

	seq_printf(m, "fast_counter=%lld\n", atomic64_inc_return(&fast_counter));
	seq_printf(m, "workload_label=%s\n", label_snapshot);
	return 0;
}

static ssize_t sync_write(struct file *file, const char __user *buf,
			  size_t count, loff_t *ppos)
{
	char tmp[sizeof(workload_label)];
	size_t len = min(count, sizeof(tmp) - 1);

	if (count > sizeof(tmp) - 1)
		return -E2BIG;

	if (copy_from_user(tmp, buf, len))
		return -EFAULT;

	tmp[len] = '\0';
	strim(tmp);

	mutex_lock(&label_lock);
	strscpy(workload_label, tmp, sizeof(workload_label));
	mutex_unlock(&label_lock);

	return count;
}

static int sync_open(struct inode *inode, struct file *file)
{
	return single_open(file, sync_show, NULL);
}

static const struct proc_ops sync_ops = {
	.proc_open = sync_open,
	.proc_read = seq_read,
	.proc_write = sync_write,
	.proc_lseek = seq_lseek,
	.proc_release = single_release,
};

static int __init sync_counter_init(void)
{
	proc_entry = proc_create(PROC_NAME, 0644, NULL, &sync_ops);
	if (!proc_entry)
		return -ENOMEM;

	pr_info("sync_counter: created /proc/%s\n", PROC_NAME);
	return 0;
}

static void __exit sync_counter_exit(void)
{
	proc_remove(proc_entry);
	pr_info("sync_counter: unloaded\n");
}

module_init(sync_counter_init);
module_exit(sync_counter_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Programming Curriculum");
MODULE_DESCRIPTION("Session 6 synchronization example");
