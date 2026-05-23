#include <linux/init.h>
#include <linux/module.h>
#include <linux/param.h>
#include <linux/smp.h>

static char *engineer_name = "ai-engineer";
module_param(engineer_name, charp, 0444);
MODULE_PARM_DESC(engineer_name, "Name printed when the module loads");

static int __init hello_kernel_init(void)
{
	unsigned int cpu;

	if (!engineer_name || !engineer_name[0])
		return -EINVAL;

	cpu = get_cpu();
	pr_info("hello_kernel: hello, %s, from cpu=%u\n", engineer_name, cpu);
	put_cpu();
	return 0;
}

static void __exit hello_kernel_exit(void)
{
	pr_info("hello_kernel: goodbye, %s\n", engineer_name);
}

module_init(hello_kernel_init);
module_exit(hello_kernel_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Programming Curriculum");
MODULE_DESCRIPTION("Session 2 minimal Linux kernel module");
