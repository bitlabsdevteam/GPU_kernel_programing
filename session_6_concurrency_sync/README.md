# Session 6: Concurrency And Synchronization

This session introduces shared state, atomics, mutexes, procfs writes, and race analysis.

## Build And Run

```bash
make
sudo insmod sync_counter.ko
cat /proc/ai_sync_counter
printf "llm-prefill" | sudo tee /proc/ai_sync_counter
cat /proc/ai_sync_counter
sudo rmmod sync_counter
make clean
```

## Production Gate

- Confirm oversized writes fail with an error.
- Confirm user input is copied before taking internal locks.
- Confirm the proc entry is not world-writable.
- Use atomics only for simple counters and locks for compound state.

## Real Kernel Job Skill

Correct locking is daily kernel work. Engineers must know which state is protected by which lock, whether the code can sleep, whether lock ordering is stable, and whether teardown can race with active operations.

## AI Infrastructure Link

Inference services can look like application problems when the root cause is contention: too many worker threads, lock-heavy driver paths, shared queues, or CPU migration. Kernel locking knowledge helps separate real compute bottlenecks from synchronization overhead.

## Advanced Extension

Document the lock scope for every shared field and add a stress loop that performs concurrent reads and writes from multiple shells. Explain why a mutex is appropriate for string state and why atomics only cover simple counters.

## Production Review Questions

- Is user input copied before internal locks are taken?
- Can any lock be taken from timer or interrupt context?
- Is lock ordering documented for compound operations?
- Can unload race with readers, writers, or pending work?

## Study Points

- atomic counters
- mutex-protected strings
- copying user input before taking locks
- procfs read/write operations
