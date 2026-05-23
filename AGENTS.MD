# Kernel Programming AI Engineer Curriculum

This repository is a phase-by-phase Linux kernel programming curriculum for an AI engineer who wants production-grade systems intuition: drivers, memory behavior, scheduling, observability, device interfaces, concurrency, networking, storage and I/O, reliability, and kernel/user boundaries.

The curriculum is intentionally grounded in what kernel engineers actually do. They usually work on drivers, memory management, scheduling, tracing, networking, storage/I/O, concurrency, and reliability. They do not load AI model weights into kernel memory as a normal design pattern.

The target standard is not "toy demo that compiles once." Each session should teach:

- A concrete kernel concept.
- A minimal but real implementation.
- Safety rules for running inside a disposable VM.
- Debugging and observability commands.
- Extension work that connects the lesson to AI infrastructure.

Do all kernel work inside a VM or throwaway cloud instance. Never load experimental kernel modules on a primary workstation.

## What Advanced Kernel Programmers Do Daily

- Device drivers: PCIe, GPU, NIC, NVMe, firmware, MMIO, DMA, interrupts, reset paths, and file operations.
- Memory management: page allocation, slab behavior, `kmalloc`, `vmalloc`, page cache, memory pressure, huge pages, NUMA placement, IOMMU mappings, page pinning, and driver-managed DMA buffers.
- Scheduling: CPU affinity, run queues, preemption, context switches, priority, latency, and throughput tradeoffs.
- Observability: kernel logs, tracepoints, ftrace, perf, kprobes, eBPF, bpftrace, and low-risk production debugging.
- Networking: packet paths, Netfilter, XDP/eBPF, queues, drops, interrupts, softirqs, and RPC tail latency.
- Storage and I/O: filesystem latency, page cache behavior, direct I/O, block layer queues, NVMe behavior, and read amplification.
- Correctness and reliability: races, lock ordering, refcounts, lifetime bugs, teardown safety, bounded user input, and rollback plans.

## Weight Loading Reality

Do not load model weights into kernel memory in this curriculum. Model weights belong in user space, filesystems, the page cache, memory-mapped files, GPU or accelerator memory, or driver-managed DMA buffers. Kernel programming teaches how those paths behave, bottleneck, and fail.

Optional AI infrastructure lab: run a user-space script that reads a large fake model file while using bpftrace or perf to observe syscalls, block latency, scheduler behavior, and memory pressure. This keeps inference data in the right place while making the kernel bottlenecks visible.

## Curriculum Map

| Level | Sessions | Daily Kernel Work Covered |
|---|---:|---|
| Beginner | 1-3 | Kernel environment, modules, logs, procfs telemetry, safe lab discipline |
| Intermediate | 4-8 | Character devices, user/kernel copying, memory allocation, locking, timers, workqueues, interrupt-like paths |
| Advanced | 9-12 | Networking, eBPF tracing, scheduler analysis, integrated telemetry agent |
| Expert extensions | Each session README | DMA concepts, NUMA, page cache, block I/O, GPU-driver mental models, production review habits |

## Repository Layout

```text
.
├── AGENTS.MD
├── README.md
├── Makefile
├── PRODUCTION_READINESS.md
├── scripts/
│   ├── env_check.sh
│   └── verify_repository.sh
├── session_1_environment/
├── session_2_hello_module/
├── session_3_procfs_telemetry/
├── session_4_character_device/
├── session_5_kernel_memory/
├── session_6_concurrency_sync/
├── session_7_deferred_work/
├── session_8_interrupt_simulation/
├── session_9_network_observer/
├── session_10_ebpf_tracing/
├── session_11_scheduler_observability/
└── session_12_capstone_ai_telemetry/
```

Each `session_N` folder is independent. Build and test one session at a time.

Read `PRODUCTION_READINESS.md` before treating any session as more than a lab exercise.

## Prerequisites

Use a recent Ubuntu, Debian, Fedora, or Arch VM with:

- Linux kernel headers matching the running kernel.
- `make`, `gcc`, `clang`, `llvm`, `bpftool`, `bpftrace`, `git`.
- Root access inside the VM.
- Snapshot/rollback support.

Ubuntu/Debian example:

```bash
sudo apt update
sudo apt install -y build-essential linux-headers-$(uname -r) clang llvm bpftool bpftrace make git
```

Fedora example:

```bash
sudo dnf install -y kernel-devel kernel-headers gcc make clang llvm bpftool bpftrace git
```

Run the environment check:

```bash
bash scripts/env_check.sh
```

## Safety Contract

Before loading any module:

1. Work inside a VM.
2. Keep a terminal open with `sudo dmesg -w`.
3. Build with warnings enabled.
4. Load only one experimental module at a time.
5. Unload modules before moving to the next session.
6. Prefer `pr_info`, tracepoints, procfs, sysfs, and eBPF over invasive hooks.
7. Never copy code from random kernel examples into production without license and API review.

Production gate:

1. Run `bash scripts/verify_repository.sh`.
2. Build the target session in a Linux VM with matching headers.
3. Run load/exercise/unload three times.
4. Confirm `dmesg` is clean after each run.
5. Confirm every created kernel interface disappears on unload.
6. Document the exact kernel version used for validation.

Standard module loop:

```bash
make
sudo insmod module_name.ko
lsmod | grep module_name
sudo dmesg | tail -50
sudo rmmod module_name
make clean
```

## Phase 1: Foundations

### Session 1: Environment And Kernel Map

Folder: `session_1_environment`

Goals:

- Understand kernel versioning, headers, config, symbols, and module build flow.
- Learn the difference between user space, kernel space, syscalls, procfs, sysfs, tracefs, and debugfs.
- Verify the VM is safe for kernel development.

Deliverables:

- Run `bash scripts/env_check.sh`.
- Read `/boot/config-$(uname -r)` or `/proc/config.gz` when available.
- Identify whether BTF, kprobes, ftrace, and eBPF are enabled.

AI engineering link:

- Kernel capability detection is the base for deploying AI inference agents to heterogeneous fleets with different tracing, driver, NUMA, storage, and BTF support.

Advanced extension:

- Record CPU topology, NUMA nodes, block devices, NICs, loaded GPU or accelerator drivers, BTF availability, and whether kprobes, ftrace, and eBPF are enabled.

### Session 2: Hello Kernel Module

Folder: `session_2_hello_module`

Goals:

- Build, load, inspect, and unload a kernel module.
- Use `module_init`, `module_exit`, `pr_info`, and module metadata.
- Understand kernel logs and module taint.

Steps:

1. Run `make`.
2. Load with `sudo insmod hello_kernel.ko`.
3. Inspect `dmesg`.
4. Unload with `sudo rmmod hello_kernel`.
5. Clean with `make clean`.

Extension:

- Add a module parameter named `engineer_name`.
- Emit the current CPU id during init.

### Session 3: Procfs Telemetry

Folder: `session_3_procfs_telemetry`

Goals:

- Expose read-only kernel telemetry through `/proc`.
- Use `seq_file` safely.
- Track module-local counters.

Steps:

1. Build and load `proc_telemetry.ko`.
2. Read `/proc/ai_kernel_telemetry`.
3. Read it multiple times and observe the counter increment.
4. Unload the module and confirm the proc entry disappears.

AI engineering link:

- Lightweight kernel telemetry is useful for diagnosing latency spikes in model-serving hosts.

Advanced extension:

- Treat procfs as an observability interface: expose stable read-only fields, avoid per-read allocation, and verify teardown while readers are active.

## Phase 2: Device Interfaces And Memory

### Session 4: Character Device

Folder: `session_4_character_device`

Goals:

- Register a character device dynamically.
- Implement `open`, `read`, `write`, and `release`.
- Understand `copy_to_user` and `copy_from_user`.

Steps:

1. Build and load `ai_char_device.ko`.
2. Use the printed major number to create a device node.
3. Write a short string to the device.
4. Read it back.
5. Remove the node and unload the module.

Example:

```bash
sudo insmod ai_char_device.ko
dmesg | tail -20
sudo mknod /dev/ai_char c MAJOR_FROM_DMESG 0
sudo chgrp developers /dev/ai_char
sudo chmod 660 /dev/ai_char
printf "tensor-cache-ready" > /dev/ai_char
cat /dev/ai_char
sudo rm /dev/ai_char
sudo rmmod ai_char_device
```

### Session 5: Kernel Memory

Folder: `session_5_kernel_memory`

Goals:

- Compare stack, static storage, `kmalloc`, `kcalloc`, and `vmalloc`.
- Learn allocation flags such as `GFP_KERNEL`.
- Avoid leaks on failure paths.

Steps:

1. Load `kmem_journal.ko`.
2. Inspect allocation addresses in `dmesg`.
3. Read `/proc/slabinfo` and `/proc/meminfo`.
4. Unload and verify cleanup logs.

AI engineering link:

- Memory locality, page cache behavior, pinned pages, huge pages, DMA buffers, and allocation failures affect inference latency, batching, and host-level utilization.

Advanced extension:

- Observe a user-space fake weight-loading workload with `/proc/meminfo`, bpftrace block-latency tracing, and scheduler traces. Keep weights out of kernel memory.

## Phase 3: Synchronization And Time

### Session 6: Concurrency And Synchronization

Folder: `session_6_concurrency_sync`

Goals:

- Use atomics, spinlocks, and mutexes in the right context.
- Understand process context versus atomic context.
- Avoid races in shared module state.

Steps:

1. Build and load `sync_counter.ko`.
2. Read `/proc/ai_sync_counter` repeatedly.
3. Write commands into the proc entry to mutate state.
4. Review locking decisions in the source.

AI engineering link:

- Lock contention, shared queues, and CPU migration can look like application latency even when the root cause is kernel or driver synchronization behavior.

Advanced extension:

- Stress concurrent reads and writes from multiple shells and document which shared fields are protected by atomics, mutexes, or spinlocks.

### Session 7: Deferred Work

Folder: `session_7_deferred_work`

Goals:

- Use timers and workqueues.
- Keep hard/atomic paths short.
- Schedule work safely and cancel it on unload.

Steps:

1. Load `deferred_work.ko`.
2. Watch periodic logs with `sudo dmesg -w`.
3. Unload and confirm delayed work is canceled.

AI engineering link:

- Deferred work patterns mirror background maintenance in high-throughput inference services.

Advanced extension:

- Expose a completed-work counter and verify that unload cannot race with a pending or running work item.

### Session 8: Interrupt Simulation

Folder: `session_8_interrupt_simulation`

Goals:

- Understand interrupt handler constraints without requiring physical hardware.
- Use a high-resolution timer to simulate event arrival.
- Move expensive processing out of the fast path.

Steps:

1. Load `irq_simulator.ko`.
2. Watch synthetic event counters.
3. Tune the `period_ms` module parameter.

AI engineering link:

- Accelerator, NIC, and NVMe latency depends on interrupt moderation, DMA completion, CPU affinity, and how quickly deferred driver work runs.

Advanced extension:

- Write a DMA/IRQ mental model for a hypothetical accelerator: user space owns model data, the driver maps DMA buffers, hardware raises interrupts, and deferred work handles slower accounting.

## Phase 4: Observability, Networking, And Runtime Behavior

### Session 9: Network Observer

Folder: `session_9_network_observer`

Goals:

- Register a Netfilter hook.
- Observe IPv4 packet metadata.
- Keep network hooks minimal and non-disruptive.

Steps:

1. Build and load `packet_observer.ko`.
2. Generate traffic with `ping 1.1.1.1`.
3. Inspect sampled logs.
4. Unload immediately after the exercise.

Safety:

- This module observes and accepts packets. Do not mutate or drop traffic in this beginner implementation.

AI engineering link:

- Distributed inference and model gateways depend on packet paths, NIC queues, drops, retransmits, and RPC tail latency.

Advanced extension:

- Compare Netfilter observation with XDP/eBPF: where each runs, what metadata is available, and why production packet observability usually starts with eBPF.

### Session 10: eBPF Tracing

Folder: `session_10_ebpf_tracing`

Goals:

- Trace kernel behavior without loading custom modules.
- Use bpftrace for syscall and block I/O latency inspection.
- Prefer observability-first debugging.

Steps:

1. Run `sudo bpftrace sys_enter_count.bt`.
2. In another shell, run common commands.
3. Stop bpftrace with `Ctrl-C`.
4. Run `sudo bpftrace block_latency.bt` during disk activity.

AI engineering link:

- eBPF is a practical way to profile inference hosts in production with lower risk than custom modules, especially for syscall frequency, block I/O latency, and page-cache-sensitive startup behavior.

Advanced extension:

- Trace a user-space fake model file read twice and explain whether page cache changes syscall and block I/O observations on the second run.

### Session 11: Scheduler Observability

Folder: `session_11_scheduler_observability`

Goals:

- Observe context switches and run queue latency.
- Connect CPU scheduling behavior to tail latency.
- Learn when thread count hurts throughput.

Steps:

1. Run `sudo bpftrace sched_switch.bt`.
2. Run a CPU workload in another shell.
3. Compare idle versus loaded traces.

AI engineering link:

- Model-serving throughput depends on CPU affinity, scheduling, NUMA placement, thread counts, driver callbacks, and contention.

Advanced extension:

- Compare idle, oversubscribed, and CPU-pinned workloads with scheduler traces, then explain when more worker threads hurt throughput.

## Phase 5: Capstone

### Session 12: AI Telemetry Kernel Agent

Folder: `session_12_capstone_ai_telemetry`

Goal:

- Combine procfs, character devices, synchronization, timers, and observability into a small telemetry agent.

Capstone requirements:

1. A module exposes `/proc/ai_telemetry_status`.
2. A character device accepts a workload label from user space.
3. A timer updates synthetic latency samples.
4. Shared state is protected with appropriate locking.
5. The module unload path cancels work and removes all kernel interfaces.
6. A short runbook explains build, load, test, and cleanup.
7. The design keeps model weights in user space and treats kernel code as telemetry and driver-interface training.

Production thinking checklist:

- What can fail during init?
- Does every successful allocation/registration have a matching cleanup?
- Can user input overflow buffers?
- Are locks held while copying to or from user space?
- Can the unload path race with active readers?
- Are logs rate-limited if the path is hot?

## Mastery Milestones

Beginner:

- Can build and load modules.
- Can read kernel logs.
- Can cleanly unload modules.
- Can explain kernel/user memory separation.

Intermediate:

- Can expose safe procfs and character-device interfaces.
- Can reason about allocation lifetime.
- Can use locks and atomics correctly for simple shared state.
- Can use timers and workqueues without unload races.

Advanced:

- Can trace scheduler, syscall, network, and I/O behavior.
- Can design minimal kernel hooks with clear failure paths.
- Can connect kernel observations to AI workload performance.
- Can explain why model weights stay in user space, page cache, accelerator memory, or driver-managed DMA buffers.
- Can write runbooks that are safe for another engineer to execute.

Expert:

- Can review kernel patches for lifetime, locking, API compatibility, and security.
- Can debug tail latency using kernel observability before changing application code.
- Can decide when not to write kernel code.

## Coding Standards

- Keep every module small, auditable, and reversible.
- Use dynamic allocation/registration where practical.
- Check every kernel API return value.
- Use `goto` cleanup paths for multi-step init.
- Prefer `seq_file` for procfs reads.
- Avoid sleeping in atomic context.
- Do not hold spinlocks across user-copy operations.
- Use bounded copies and explicit string termination.
- Keep logs useful and sparse.
- Unload cleanly under repeated load/unload cycles.

## Suggested Weekly Plan

Week 1:

- Session 1 and 2.
- Outcome: module build confidence.

Week 2:

- Session 3 and 4.
- Outcome: user/kernel interface confidence.

Week 3:

- Session 5 and 6.
- Outcome: memory and synchronization confidence.

Week 4:

- Session 7 and 8.
- Outcome: event-driven kernel code confidence.

Week 5:

- Session 9, 10, and 11.
- Outcome: observability and host-performance intuition.

Week 6:

- Session 12 capstone.
- Outcome: integrated kernel telemetry agent.

## Final Evaluation

An AI engineer completes this project when they can:

1. Explain each session's kernel concept without reading the source.
2. Build, load, test, and unload every module in a VM.
3. Trace syscall, block I/O, and scheduler behavior using eBPF.
4. Identify at least five safety issues in a deliberately flawed kernel module.
5. Explain how kernel scheduling, memory allocation, page cache behavior, networking, driver paths, and I/O queues can affect inference latency.
6. Explain why loading AI weights into kernel memory is the wrong lesson for this curriculum.
