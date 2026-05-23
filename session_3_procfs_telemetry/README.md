# Session 3: Procfs Telemetry

This session exposes read-only module telemetry through `/proc` using `seq_file`.

## Build And Run

```bash
make
sudo insmod proc_telemetry.ko
cat /proc/ai_kernel_telemetry
cat /proc/ai_kernel_telemetry
sudo rmmod proc_telemetry
make clean
```

## Production Gate

- Confirm `/proc/ai_kernel_telemetry` is read-only.
- Confirm the proc entry disappears after unload.
- Confirm repeated reads do not allocate memory or emit hot-path logs.
- Prefer `seq_file` for all multi-line procfs output.

## Real Kernel Job Skill

Kernel engineers frequently add narrow observability interfaces before making larger changes. A read-only procfs file is a first example of exposing internal state while keeping lifetime, permissions, and unload cleanup auditable.

## AI Infrastructure Link

Model-serving incidents often begin with simple questions: are counters moving, are errors rising, and did a kernel-facing component reload cleanly? Lightweight telemetry helps diagnose latency spikes without adding invasive hooks.

## Advanced Extension

Add fields that distinguish reads, module uptime, and the CPU that served the last read. Keep the interface read-only and use `seq_file`; do not allocate memory on every read.

## Production Review Questions

- Does the proc entry disappear after unload?
- Can repeated reads race with module teardown?
- Are counters atomic or otherwise protected correctly?
- Is the exported data stable enough for scripts to parse?

## Study Points

- `proc_create`
- `seq_file`
- atomic counters
- proc entry cleanup
