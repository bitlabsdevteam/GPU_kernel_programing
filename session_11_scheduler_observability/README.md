# Session 11: Scheduler Observability

This session connects scheduling behavior to latency.

## Run

```bash
sudo bpftrace sched_switch.bt
```

In another shell, create CPU pressure:

```bash
yes > /dev/null &
yes > /dev/null &
jobs
kill %1 %2
```

## Production Gate

- Run scheduler tracing for bounded intervals only.
- Avoid tracing every context switch on a busy production host without sampling or aggregation.
- Capture workload metadata with the trace so results are interpretable.
- Prefer read-only observability before changing CPU affinity or thread counts.

## Real Kernel Job Skill

Scheduler analysis is about run queues, context switches, CPU pressure, affinity, preemption, and workload placement. Kernel engineers use these signals to decide whether latency comes from CPU saturation, lock contention, wakeup delays, or poor placement.

## AI Infrastructure Link

Model serving tail latency is sensitive to CPU thread count, tokenization workers, network threads, storage reads, GPU driver callbacks, and NUMA placement. Scheduler traces help show when more concurrency hurts throughput.

## Advanced Extension

Run the trace while pinning a CPU workload with `taskset` in the VM. Compare idle, oversubscribed, and pinned cases, then explain how CPU affinity might help or hurt an inference server.

## Production Review Questions

- Is tracing scoped tightly enough for a busy system?
- Did you capture what workload was running during the trace?
- Are you seeing runnable delay, voluntary context switches, or CPU saturation?
- Would changing thread count or affinity be safer than changing kernel code?

## Study Points

- context switch frequency
- runnable tasks
- CPU contention
- AI serving tail latency
