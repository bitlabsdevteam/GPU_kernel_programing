# Session 5: Kernel Memory

This session compares common kernel allocation styles and their cleanup requirements.

## Build And Run

```bash
make
sudo insmod kmem_journal.ko
sudo dmesg | tail -20
cat /proc/meminfo | head
sudo rmmod kmem_journal
make clean
```

## Production Gate

- Confirm every allocation has a matching cleanup path.
- Confirm failure labels free only resources that were successfully allocated.
- Do not log raw kernel pointers or sensitive memory contents.
- Run repeated load/unload cycles and check `dmesg` for allocator warnings.

## Real Kernel Job Skill

Kernel engineers reason about allocation size, lifetime, context, locality, failure paths, and fragmentation every day. The key distinction is not just which allocator works, but whether it is valid in the current context and recoverable when it fails.

## AI Infrastructure Link

AI workloads stress memory through page cache, memory-mapped model files, pinned pages, huge pages, NUMA placement, and driver-managed DMA buffers. This session keeps code small while building the vocabulary needed to debug memory pressure and loading stalls.

## Advanced Extension

Extend the notes with a user-space fake weight-loading experiment: create a large file, read it repeatedly, and observe `/proc/meminfo`, page cache behavior, block latency with bpftrace, and scheduler effects. Keep model weights out of kernel memory.

## Production Review Questions

- Can every allocation fail without leaking earlier allocations?
- Is the allocation valid in the current sleep or atomic context?
- Would `kmalloc`, `kcalloc`, `vmalloc`, page allocation, or user-space memory be the right place for this data?
- Could page pinning, NUMA placement, or DMA mapping change latency behavior?

## Study Points

- static storage
- `kmalloc`
- `kcalloc`
- `vmalloc`
- cleanup paths with `goto`
