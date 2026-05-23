# Kernel Programming Curriculum For AI Infrastructure Engineers

This repository is a 12-session Linux kernel programming curriculum for engineers who want production-grade systems intuition. The goal is not to put AI model logic in the kernel. The goal is to understand the kernel subsystems that shape model-serving latency, throughput, reliability, and observability.

All module work must happen inside a disposable Linux VM or throwaway cloud instance. Never load experimental kernel modules on a primary workstation.

## What Advanced Kernel Programmers Do Daily

Advanced kernel work is usually about operating-system interfaces and hardware paths:

- Device drivers: PCIe devices, GPUs, NICs, NVMe, firmware loading, MMIO, DMA, interrupts, reset paths, and file operations.
- Memory management: page allocation, slab behavior, `kmalloc`, `vmalloc`, page cache, memory pressure, huge pages, NUMA placement, IOMMU mappings, page pinning, and driver-managed DMA buffers.
- Scheduling: CPU affinity, run queues, preemption, context switches, priority, latency, and throughput tradeoffs.
- Observability: kernel logs, tracepoints, ftrace, perf, kprobes, eBPF, bpftrace, and low-risk production debugging.
- Networking: packet paths, Netfilter, XDP/eBPF, queues, drops, interrupts, softirqs, and RPC tail latency.
- Storage and I/O: filesystem latency, page cache behavior, direct I/O, block layer queues, NVMe behavior, and read amplification.
- Correctness and reliability: races, lock ordering, refcounts, lifetime bugs, teardown safety, bounded user input, and rollback plans.

## Weight Loading Reality

Do not load model weights into kernel memory in this curriculum. Real model weights belong in user space, filesystems, the page cache, memory-mapped files, GPU or accelerator memory, or driver-managed DMA buffers. Kernel programming helps you understand how those paths behave, bottleneck, and fail.

A useful AI-oriented lab is to read a large fake model file from user space while observing syscalls, block latency, scheduling, and memory pressure with bpftrace, perf, `/proc/meminfo`, and kernel logs. That teaches the right lesson: weight loading stresses storage, page cache, memory reclaim, CPU scheduling, and driver paths without turning the kernel into an inference runtime.

## Curriculum Map

| Level | Sessions | Daily Kernel Work Covered |
|---|---:|---|
| Beginner | 1-3 | Environment validation, modules, logs, procfs telemetry, lab safety |
| Intermediate | 4-8 | Character devices, user/kernel copying, memory allocation, locking, timers, workqueues, interrupt-like paths |
| Advanced | 9-12 | Networking, eBPF tracing, scheduler analysis, integrated telemetry agent |
| Expert extensions | Each session | DMA concepts, NUMA, page cache, block I/O, GPU-driver mental models, production review habits |

## Sessions

1. `session_1_environment`: kernel versioning, headers, config, symbols, BTF, and tracing capability detection.
2. `session_2_hello_module`: module lifecycle, parameters, CPU identity, taint awareness, and logging discipline.
3. `session_3_procfs_telemetry`: read-only procfs telemetry with `seq_file` and counters.
4. `session_4_character_device`: file operations, dynamic device registration, and safe user/kernel copying.
5. `session_5_kernel_memory`: stack, static storage, `kmalloc`, `kcalloc`, `vmalloc`, page cache concepts, and pinned-memory discussion.
6. `session_6_concurrency_sync`: atomics, mutexes, spinlocks, race analysis, and lock scope.
7. `session_7_deferred_work`: timers and workqueues as a model for background driver maintenance.
8. `session_8_interrupt_simulation`: interrupt-like fast paths, deferred processing, and DMA/IRQ mental models.
9. `session_9_network_observer`: Netfilter packet observation, metadata, hot-path sampling, and XDP/eBPF comparison.
10. `session_10_ebpf_tracing`: syscall and block I/O latency tracing without custom modules.
11. `session_11_scheduler_observability`: context switches, CPU pressure, affinity, and tail latency.
12. `session_12_capstone_ai_telemetry`: procfs, character devices, timers, locking, cleanup, and runbook discipline.

## Safety Contract

Before loading any module:

1. Work inside a VM.
2. Keep a terminal open with `sudo dmesg -w`.
3. Build with warnings enabled where practical.
4. Load only one experimental module at a time.
5. Unload modules before moving to the next session.
6. Prefer `pr_info`, tracepoints, procfs, sysfs, and eBPF over invasive hooks.
7. Never copy random kernel examples into production without license, API, and security review.

Standard module loop:

```bash
make
sudo insmod module_name.ko
lsmod | grep module_name
sudo dmesg | tail -50
sudo rmmod module_name
make clean
```

## Validation

Run the repository checks from the project root:

```bash
bash scripts/verify_repository.sh
```

Run the environment check inside the Linux VM:

```bash
bash scripts/env_check.sh
```

For module sessions, build, load, exercise, and unload three times in a disposable VM with matching kernel headers. Confirm `dmesg` is clean after each run and every created `/proc`, `/sys`, or `/dev` interface disappears on unload.

## Learning Acceptance Criteria

A learner completing this curriculum should be able to:

1. Explain why AI model weights stay out of kernel space.
2. Map AI latency symptoms to kernel subsystems: scheduling, memory, storage, networking, and driver paths.
3. Use eBPF or bpftrace before writing invasive kernel code.
4. Review a small module for lifecycle, locking, input bounds, cleanup safety, and hot-path logging.
5. Explain how kernel scheduling, memory allocation, page cache behavior, and I/O queues can affect inference latency.
