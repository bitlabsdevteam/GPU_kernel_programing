# Session 4: Character Device

This session introduces a minimal character device, the foundation for many driver user-space interfaces.

## Build And Run

```bash
make
sudo insmod ai_char_device.ko
ls -l /dev/ai_char
printf "tensor-cache-ready" | sudo tee /dev/ai_char
cat /dev/ai_char
sudo rmmod ai_char_device
make clean
```

Modern udev should create `/dev/ai_char`. If it does not, use the major number printed in `dmesg` and create it manually with `mknod`.

## Production Gate

- Confirm oversized writes fail instead of being silently truncated.
- Confirm no lock is held while copying data from user space.
- Confirm `/dev/ai_char` disappears after unload.
- Keep device permissions restricted to the users or group that need access.

## Real Kernel Job Skill

Character devices teach the core driver pattern: register a device, implement file operations, copy bounded data between user and kernel space, and remove all interfaces on teardown. These skills transfer directly to simple control planes for real drivers.

## AI Infrastructure Link

GPU, accelerator, and telemetry drivers often expose device files for control, status, or buffer coordination. Model weights still remain in user space or driver-managed memory, but character-device patterns explain how user-space runtimes talk to kernel drivers.

## Advanced Extension

Audit the device as if it controlled an accelerator queue: verify permissions, oversized writes, concurrent readers and writers, cleanup order, and whether user-copy operations happen outside spinlocked regions.

## Production Review Questions

- What happens if `copy_from_user` only copies part of the buffer?
- Can two writers corrupt shared state?
- Does every successful registration have a matching unregister path?
- Are device permissions appropriate for a multi-user inference host?

## Study Points

- dynamic major allocation
- `struct cdev`
- `copy_from_user`
- `simple_read_from_buffer`
- cleanup order
