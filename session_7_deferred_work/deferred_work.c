#include <linux/atomic.h>
#include <linux/init.h>
#include <linux/jiffies.h>
#include <linux/module.h>
#include <linux/workqueue.h>

static unsigned int interval_ms = 1000;
module_param(interval_ms, uint, 0444);
MODULE_PARM_DESC(interval_ms, "Delayed work interval in milliseconds");

static unsigned int log_every = 10;
module_param(log_every, uint, 0444);
MODULE_PARM_DESC(log_every, "Log one message every N work executions");

static atomic64_t tick_count = ATOMIC64_INIT(0);
static struct delayed_work telemetry_work;

static void telemetry_workfn(struct work_struct *work)
{
	u64 tick = atomic64_inc_return(&tick_count);

	if (log_every > 0 && tick % log_every == 0)
		pr_info_ratelimited("deferred_work: telemetry tick=%llu\n", tick);

	schedule_delayed_work(&telemetry_work, msecs_to_jiffies(interval_ms));
}

static int __init deferred_work_init(void)
{
	if (interval_ms < 100 || interval_ms > 60000)
		return -EINVAL;

	INIT_DELAYED_WORK(&telemetry_work, telemetry_workfn);
	schedule_delayed_work(&telemetry_work, 0);
	pr_info("deferred_work: started interval_ms=%u log_every=%u\n",
		interval_ms, log_every);
	return 0;
}

static void __exit deferred_work_exit(void)
{
	cancel_delayed_work_sync(&telemetry_work);
	pr_info("deferred_work: stopped ticks=%lld\n", atomic64_read(&tick_count));
}

module_init(deferred_work_init);
module_exit(deferred_work_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Programming Curriculum");
MODULE_DESCRIPTION("Session 7 delayed work example");
