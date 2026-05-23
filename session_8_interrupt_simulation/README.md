# Session 8: Interrupt Simulation

This session uses a high-resolution timer to simulate interrupt-like event arrival and deferred processing.

## Build And Run

```bash
make
sudo insmod irq_simulator.ko period_ms=100
sudo dmesg -w
sudo rmmod irq_simulator
make clean
```

## Production Gate

- Confirm `period_ms` is immutable after load and rejects unsafe values.
- Keep timer callbacks short and move non-trivial work to a workqueue.
- Confirm logs are sampled and rate-limited.
- Confirm `hrtimer_cancel` and `flush_work` complete during unload.

## Real Kernel Job Skill

Interrupt handlers and timer callbacks must do little work, avoid sleeping, and hand off expensive processing to safer contexts. This is the core mental model behind real driver IRQ handlers, bottom halves, and queue completion paths.

## AI Infrastructure Link

Accelerators, NICs, and NVMe devices notify the CPU through interrupt and queue mechanisms. AI latency can depend on interrupt moderation, DMA completion, CPU affinity, and how quickly deferred driver work runs.

## Advanced Extension

Write a short DMA/IRQ design note for a hypothetical accelerator: user space owns the model, the driver maps DMA buffers, hardware raises an interrupt, the fast path records completion, and a workqueue handles slower accounting.

## Production Review Questions

- Does the fast path avoid sleeping and heavy logging?
- Are shared counters safe across timer and workqueue contexts?
- Can cancellation race with a callback already running?
- What work belongs in an IRQ-like path versus deferred context?

## Study Points

- high-resolution timers
- fast path versus bottom half
- work scheduling from timer context
- unload synchronization
