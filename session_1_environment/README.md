# Session 1: Environment And Kernel Map

This session validates the development VM and maps the kernel interfaces used in later sessions.

## Tasks

1. Run `bash ../scripts/env_check.sh`.
2. Record the kernel version with `uname -a`.
3. Find the kernel headers at `/lib/modules/$(uname -r)/build`.
4. Confirm whether BTF exists at `/sys/kernel/btf/vmlinux`.
5. Open a log watcher with `sudo dmesg -w`.

## Production Gate

- Use a disposable VM or a dedicated lab host.
- Record the kernel version, distro, architecture, and enabled tracing features.
- Do not continue to module sessions until matching kernel headers are installed.
- Save the output of `../scripts/env_check.sh` with the session notes.

## Real Kernel Job Skill

Kernel engineers start by proving what kernel they are actually running, which headers match it, which configs are enabled, and which observability surfaces are available. This is the same habit used before debugging drivers, memory pressure, scheduler behavior, packet drops, or block I/O latency on a real fleet.

## AI Infrastructure Link

AI systems run across heterogeneous hosts with different kernels, accelerators, BTF availability, tracing permissions, NUMA layouts, and storage stacks. Capability detection tells you whether you can use eBPF, perf, tracefs, or lower-level logs before changing application code.

## Advanced Extension

Map the host as if it were an inference node: record CPU topology, NUMA nodes, block devices, NICs, loaded GPU or accelerator drivers, BTF availability, and whether kprobes, ftrace, and eBPF are enabled. Do not load experimental modules outside the VM.

## Production Review Questions

- Are the running kernel, headers, and module build tree an exact match?
- Is the machine disposable, snapshotted, or otherwise safe to break?
- Which tracing mechanism is lowest risk for this host?
- What kernel capability difference would make results invalid across machines?

## Questions

- What is the difference between `/proc`, `/sys`, `tracefs`, and `debugfs`?
- Why must kernel headers match the running kernel?
- Why is eBPF often safer than loading a custom kernel module?
