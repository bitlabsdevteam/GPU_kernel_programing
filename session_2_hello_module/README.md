# Session 2: Hello Kernel Module

This session introduces the module lifecycle, kernel logging, module parameters, and the discipline of clean load and unload behavior.

## Build And Run

```bash
make
sudo insmod hello_kernel.ko engineer_name="$(whoami)"
sudo dmesg | tail -20
sudo rmmod hello_kernel
make clean
```

## Production Gate

- Reject empty `engineer_name` parameters.
- Load and unload the module three times while watching `sudo dmesg -w`.
- Confirm no warning, taint surprise, or lingering module remains after unload.
- Treat this as a smoke-test pattern for later modules.

## Real Kernel Job Skill

Every driver or kernel feature has lifecycle edges: init, parameter validation, registration, operational logging, error handling, and exit. This module is intentionally small so those edges are visible before hardware, interrupts, or complex shared state are involved.

## AI Infrastructure Link

Inference hosts often carry vendor drivers and out-of-tree modules. Understanding module taint, load parameters, CPU identity, and kernel logs helps distinguish application latency from host or driver behavior.

## Advanced Extension

Add an `engineer_name` parameter if it is not present, reject empty values, and log the current CPU id during init. Then compare logs from repeated load/unload cycles while watching `sudo dmesg -w`.

## Production Review Questions

- Does every init path have a matching exit path?
- Are module parameters validated before use?
- Are logs useful without being noisy or leaking sensitive details?
- Is the module still unloadable after repeated failures or reloads?

## Study Points

- `module_init` and `module_exit`
- module parameters
- kernel log levels
- module metadata
