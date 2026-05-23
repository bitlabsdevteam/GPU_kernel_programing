#include <linux/atomic.h>
#include <linux/hrtimer.h>
#include <linux/init.h>
#include <linux/ktime.h>
#include <linux/module.h>
#include <linux/workqueue.h>

static unsigned int period_ms = 250;
module_param(period_ms, uint, 0444);
MODULE_PARM_DESC(period_ms, "Synthetic interrupt period in milliseconds");

static unsigned int log_every = 10;
module_param(log_every, uint, 0444);
MODULE_PARM_DESC(log_every, "Log one message every N processed events");

static struct hrtimer event_timer;
static struct work_struct bottom_half_work;
static atomic64_t event_count = ATOMIC64_INIT(0);

static void bottom_half_workfn(struct work_struct *work)
{
	u64 events = atomic64_read(&event_count);

	if (log_every > 0 && events % log_every == 0)
		pr_info_ratelimited("irq_simulator: processed synthetic events=%llu\n",
				    events);
}

static enum hrtimer_restart event_timer_fn(struct hrtimer *timer)
{
	atomic64_inc(&event_count);
	schedule_work(&bottom_half_work);
	hrtimer_forward_now(timer, ms_to_ktime(period_ms));
	return HRTIMER_RESTART;
}

static int __init irq_simulator_init(void)
{
	if (period_ms < 10 || period_ms > 60000)
		return -EINVAL;

	INIT_WORK(&bottom_half_work, bottom_half_workfn);
	hrtimer_init(&event_timer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
	event_timer.function = event_timer_fn;
	hrtimer_start(&event_timer, ms_to_ktime(period_ms), HRTIMER_MODE_REL);
	pr_info("irq_simulator: started period_ms=%u log_every=%u\n",
		period_ms, log_every);
	return 0;
}

static void __exit irq_simulator_exit(void)
{
	hrtimer_cancel(&event_timer);
	flush_work(&bottom_half_work);
	pr_info("irq_simulator: stopped events=%lld\n", atomic64_read(&event_count));
}

module_init(irq_simulator_init);
module_exit(irq_simulator_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Programming Curriculum");
MODULE_DESCRIPTION("Session 8 synthetic interrupt simulation");
