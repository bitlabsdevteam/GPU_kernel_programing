#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/fs.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/string.h>
#include <linux/uaccess.h>
#include <linux/version.h>

#define DEVICE_NAME "ai_char"
#define CLASS_NAME "ai_kernel"
#define BUFFER_SIZE 128

#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 4, 0)
#define AI_CLASS_CREATE(name) class_create(name)
#else
#define AI_CLASS_CREATE(name) class_create(THIS_MODULE, name)
#endif

static dev_t dev_number;
static struct cdev ai_cdev;
static struct class *ai_class;
static char device_buffer[BUFFER_SIZE] = "empty\n";
static size_t device_buffer_len = 6;
static DEFINE_MUTEX(buffer_lock);

static int ai_open(struct inode *inode, struct file *file)
{
	pr_debug("ai_char_device: open\n");
	return 0;
}

static int ai_release(struct inode *inode, struct file *file)
{
	pr_debug("ai_char_device: release\n");
	return 0;
}

static ssize_t ai_read(struct file *file, char __user *user_buffer,
		       size_t count, loff_t *ppos)
{
	char snapshot[BUFFER_SIZE];
	size_t len;

	mutex_lock(&buffer_lock);
	len = device_buffer_len;
	memcpy(snapshot, device_buffer, len);
	mutex_unlock(&buffer_lock);

	return simple_read_from_buffer(user_buffer, count, ppos, snapshot, len);
}

static ssize_t ai_write(struct file *file, const char __user *user_buffer,
			size_t count, loff_t *ppos)
{
	size_t len = min(count, (size_t)BUFFER_SIZE - 2);
	char tmp[BUFFER_SIZE];

	if (count > BUFFER_SIZE - 2)
		return -E2BIG;

	if (copy_from_user(tmp, user_buffer, len))
		return -EFAULT;

	tmp[len] = '\0';
	strim(tmp);

	mutex_lock(&buffer_lock);
	device_buffer_len = scnprintf(device_buffer, sizeof(device_buffer),
				      "%s\n", tmp);
	mutex_unlock(&buffer_lock);

	return count;
}

static const struct file_operations ai_fops = {
	.owner = THIS_MODULE,
	.open = ai_open,
	.read = ai_read,
	.write = ai_write,
	.release = ai_release,
};

static int __init ai_char_init(void)
{
	int ret;
	struct device *device;

	ret = alloc_chrdev_region(&dev_number, 0, 1, DEVICE_NAME);
	if (ret)
		return ret;

	cdev_init(&ai_cdev, &ai_fops);
	ai_cdev.owner = THIS_MODULE;

	ret = cdev_add(&ai_cdev, dev_number, 1);
	if (ret)
		goto unregister_region;

	ai_class = AI_CLASS_CREATE(CLASS_NAME);
	if (IS_ERR(ai_class)) {
		ret = PTR_ERR(ai_class);
		goto delete_cdev;
	}

	device = device_create(ai_class, NULL, dev_number, NULL, DEVICE_NAME);
	if (IS_ERR(device)) {
		ret = PTR_ERR(device);
		goto destroy_class;
	}

	pr_info("ai_char_device: created /dev/%s major=%d minor=%d\n",
		DEVICE_NAME, MAJOR(dev_number), MINOR(dev_number));
	return 0;

destroy_class:
	class_destroy(ai_class);
delete_cdev:
	cdev_del(&ai_cdev);
unregister_region:
	unregister_chrdev_region(dev_number, 1);
	return ret;
}

static void __exit ai_char_exit(void)
{
	device_destroy(ai_class, dev_number);
	class_destroy(ai_class);
	cdev_del(&ai_cdev);
	unregister_chrdev_region(dev_number, 1);
	pr_info("ai_char_device: unloaded\n");
}

module_init(ai_char_init);
module_exit(ai_char_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Programming Curriculum");
MODULE_DESCRIPTION("Session 4 character device example");
