# Production Readiness Standard

This project teaches kernel programming, but every session should be reviewed with production discipline. "Production ready" here means the code is intentionally scoped, reversible, auditable, and safe to evaluate in a controlled Linux environment. It does not mean these modules should be deployed to a fleet unchanged.

## Release Gate

Before any session is treated as production-quality training material:

1. Build in a disposable Linux VM whose kernel headers match `uname -r`.
2. Build with `make W=1` when supported by the target kernel tree.
3. Load, exercise, and unload the module three times without warnings, leaks, or stuck interfaces.
4. Watch `sudo dmesg -w` during the full test.
5. Confirm every created `/proc`, `/sys`, or `/dev` interface disappears on unload.
6. Confirm all module parameters have safe bounds.
7. Confirm hot-path logs are rate-limited or sampled.
8. Confirm user input is bounded and rejected when too large.
9. Confirm code does not sleep in atomic context.
10. Prefer eBPF or tracepoints over custom kernel modules for production observability.

## Code Review Checklist

- Init paths use single-exit cleanup labels after partial registration.
- Cleanup order is the reverse of init order.
- No user-copy operation happens while holding a spinlock.
- No mutex is taken from timer, interrupt, or other atomic context.
- No raw kernel addresses are logged.
- No world-writable kernel control interface exists unless explicitly justified.
- All logs are actionable and sparse.
- Module parameters reject unsafe zero or extreme values.
- The module remains useful when debug logging is disabled.
- The README includes exact build, load, test, unload, and rollback steps.

## Support Boundary

These sessions are examples for controlled education and internal prototyping. A real production kernel component also needs:

- Target kernel/version support matrix.
- CI on every supported kernel.
- Static analysis such as `sparse`, `smatch`, or compiler warning gates.
- Fault-injection tests.
- Security review.
- Observability budget review.
- Rollout and rollback plan.
- Ownership and incident response path.

