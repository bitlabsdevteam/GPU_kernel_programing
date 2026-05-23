# Session 12: Capstone AI Telemetry Agent

The capstone combines a character device, procfs status, a timer, bounded user input, and synchronized shared state.

## Build And Run

```bash
make
sudo insmod ai_telemetry_agent.ko sample_period_ms=250
ls -l /dev/ai_telemetry
printf "llm-decode-batch-8" | sudo tee /dev/ai_telemetry
cat /dev/ai_telemetry
cat /proc/ai_telemetry_status
sleep 2
cat /proc/ai_telemetry_status
sudo rmmod ai_telemetry_agent
make clean
```

## Production Gate

- Confirm timer state is protected with interrupt-safe locking.
- Confirm oversized labels are rejected.
- Confirm `/dev/ai_telemetry` and `/proc/ai_telemetry_status` disappear after unload.
- Confirm the load/exercise/unload loop passes three times on the target kernel.
- Review `PRODUCTION_READINESS.md` before extending the module.

## Real Kernel Job Skill

The capstone combines the everyday review surface of a small driver-like component: registration order, file operations, procfs status, timers, locks, parameter validation, input bounds, and teardown safety.

## AI Infrastructure Link

The agent models a telemetry control plane around an AI workload label and synthetic latency samples. It does not load model weights into kernel memory; it teaches how kernel-facing telemetry and driver-style interfaces can support user-space inference systems.

## Advanced Extension

Pair the module with a user-space workload that reads a large fake model file and updates the workload label. Observe syscalls, block latency, scheduler behavior, and the capstone status interface together, then write a short incident-style summary.

## Production Review Questions

- What can fail during init, and does each failure path unwind correctly?
- Are locks held across user-copy operations?
- Can the timer, procfs reader, character-device operations, or unload path race?
- Are all interfaces removed and all work canceled before module memory can be freed?

## Review Checklist

- Every init step has a cleanup step.
- User input is bounded and explicitly terminated.
- Shared state is protected by a mutex.
- The timer is canceled before module unload completes.
- The proc entry and character device are removed on unload.

## Extension Ideas

- Add per-CPU counters.
- Add a tracepoint-based user-space observer.
- Export percentiles instead of max latency.
- Add a user-space load generator that writes workload labels during inference tests.
