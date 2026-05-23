# Session 7: Deferred Work

This session uses delayed work to model periodic background maintenance in kernel code.

## Build And Run

```bash
make
sudo insmod deferred_work.ko interval_ms=500
sudo dmesg -w
sudo rmmod deferred_work
make clean
```

## Production Gate

- Confirm `interval_ms` is immutable after load and rejects unsafe values.
- Confirm periodic logs are sampled and rate-limited.
- Confirm `cancel_delayed_work_sync` runs during unload.
- Confirm unload cannot race with a pending work item.

## Real Kernel Job Skill

Drivers often split work into fast paths and background maintenance: polling status, refreshing state, handling recovery, or draining queues. Workqueues require careful cancellation so code cannot run after module memory is gone.

## AI Infrastructure Link

High-throughput inference hosts rely on background work too: queue maintenance, telemetry flushing, memory cleanup, and driver health checks. Deferred work patterns explain why maintenance can create periodic latency spikes.

## Advanced Extension

Add a counter for completed work items and expose it through a read-only status interface. Verify unload while work is pending and explain why synchronous cancellation matters.

## Production Review Questions

- Is the period bounded to prevent log floods or CPU churn?
- Can work reschedule itself after teardown starts?
- Are logs sampled or rate-limited on periodic paths?
- Does cleanup wait until running work is finished?

## Study Points

- `delayed_work`
- `schedule_delayed_work`
- `cancel_delayed_work_sync`
- periodic background processing
