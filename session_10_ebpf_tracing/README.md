# Session 10: eBPF Tracing

This session uses bpftrace scripts instead of custom kernel modules.

## Run

```bash
sudo bpftrace sys_enter_count.bt
sudo bpftrace block_latency.bt
```

Use `Ctrl-C` to print summaries and exit.

## Production Gate

- Prefer tracepoints over kprobes when a stable tracepoint exists.
- Run bpftrace scripts with explicit time windows and stop conditions.
- Verify scripts do not print high-cardinality data on busy hosts.
- Record kernel version and BTF availability before comparing results across machines.

## Real Kernel Job Skill

Modern kernel debugging often starts with tracepoints, bpftrace, perf, or ftrace instead of new kernel code. The job skill is choosing a stable observation point, bounding overhead, and collecting enough workload context to explain the result.

## AI Infrastructure Link

Weight loading and inference startup are user-space workloads that can be observed through syscalls, block I/O latency, page cache effects, and scheduling behavior. eBPF lets you investigate those paths before touching drivers or modules.

## Advanced Extension

Create a large fake model file in user space, read it with common tools, and run the syscall and block-latency scripts during the read. Explain whether the second read changes because of page cache behavior.

## Production Review Questions

- Is a tracepoint available before falling back to a kprobe?
- Is tracing bounded by time, aggregation, or sampling?
- Could the script emit high-cardinality keys on a busy host?
- Is the kernel version and BTF availability recorded with the results?

## Study Points

- tracepoints
- syscall frequency
- block I/O latency
- low-risk production observability
