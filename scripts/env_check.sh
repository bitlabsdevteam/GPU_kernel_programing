#!/usr/bin/env bash
set -u

echo "== Kernel Programming Environment Check =="
echo "Kernel: $(uname -r)"
echo "Machine: $(uname -m)"
echo

check_cmd() {
  if command -v "$1" >/dev/null 2>&1; then
    echo "[ok] $1: $(command -v "$1")"
  else
    echo "[missing] $1"
  fi
}

check_path() {
  if [ -e "$1" ]; then
    echo "[ok] $1"
  else
    echo "[missing] $1"
  fi
}

check_cmd make
check_cmd gcc
check_cmd clang
check_cmd bpftool
check_cmd bpftrace
check_cmd modinfo
check_cmd insmod
check_cmd rmmod
echo

check_path "/lib/modules/$(uname -r)/build"
check_path "/sys/kernel/tracing"
check_path "/sys/kernel/debug/tracing"
check_path "/sys/kernel/btf/vmlinux"
echo

if [ -r "/boot/config-$(uname -r)" ]; then
  CONFIG_FILE="/boot/config-$(uname -r)"
elif [ -r /proc/config.gz ]; then
  CONFIG_FILE="/proc/config.gz"
else
  CONFIG_FILE=""
fi

if [ -n "$CONFIG_FILE" ]; then
  echo "Config source: $CONFIG_FILE"
  if [[ "$CONFIG_FILE" == *.gz ]]; then
    zcat "$CONFIG_FILE" | grep -E 'CONFIG_(BPF|BPF_SYSCALL|KPROBES|FTRACE|DEBUG_INFO_BTF)=' || true
  else
    grep -E 'CONFIG_(BPF|BPF_SYSCALL|KPROBES|FTRACE|DEBUG_INFO_BTF)=' "$CONFIG_FILE" || true
  fi
else
  echo "[warn] Kernel config not readable from /boot/config-* or /proc/config.gz"
fi

echo
echo "Run kernel modules only inside a disposable VM."

