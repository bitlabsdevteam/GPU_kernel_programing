#include <linux/init.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/vmalloc.h>

#define KMALLOC_SIZE 256
#define VMALLOC_SIZE (16 * 1024)

static char static_buffer[64] = "static-kernel-storage";
static char *kmalloc_buffer;
static u64 *kcalloc_samples;
static void *vmalloc_region;

static int __init kmem_journal_init(void)
{
	kmalloc_buffer = kmalloc(KMALLOC_SIZE, GFP_KERNEL);
	if (!kmalloc_buffer)
		return -ENOMEM;

	kcalloc_samples = kcalloc(32, sizeof(*kcalloc_samples), GFP_KERNEL);
	if (!kcalloc_samples)
		goto free_kmalloc;

	vmalloc_region = vmalloc(VMALLOC_SIZE);
	if (!vmalloc_region)
		goto free_kcalloc;

	snprintf(kmalloc_buffer, KMALLOC_SIZE, "kmalloc-buffer-ready");
	kcalloc_samples[0] = 42;

	pr_info("kmem_journal: allocated static=%zu kmalloc=%u kcalloc=%zu vmalloc=%u bytes\n",
		sizeof(static_buffer), KMALLOC_SIZE,
		32 * sizeof(*kcalloc_samples), VMALLOC_SIZE);
	return 0;

free_kcalloc:
	kfree(kcalloc_samples);
free_kmalloc:
	kfree(kmalloc_buffer);
	return -ENOMEM;
}

static void __exit kmem_journal_exit(void)
{
	vfree(vmalloc_region);
	kfree(kcalloc_samples);
	kfree(kmalloc_buffer);
	pr_info("kmem_journal: freed all allocations\n");
}

module_init(kmem_journal_init);
module_exit(kmem_journal_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Programming Curriculum");
MODULE_DESCRIPTION("Session 5 kernel memory allocation example");
