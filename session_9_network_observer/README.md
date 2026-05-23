# Session 9: Network Observer

This session registers a Netfilter hook to observe IPv4 packet metadata without mutating traffic.

## Build And Run

```bash
make
sudo insmod packet_observer.ko sample_every=10
ping -c 5 1.1.1.1
sudo dmesg | tail -30
sudo rmmod packet_observer
make clean
```

## Production Gate

- Confirm `sample_every` is nonzero and immutable after load.
- Confirm the hook only observes and returns `NF_ACCEPT`.
- Keep packet-path logging sampled and rate-limited.
- Test only on a disposable VM or isolated namespace because network hooks are high blast-radius.

## Real Kernel Job Skill

Networking kernel work involves hot paths, packet metadata, queues, drops, and strict performance budgets. Even an accept-only hook must be treated carefully because it runs in a high-frequency path.

## AI Infrastructure Link

Distributed inference, embedding services, and model gateways are sensitive to RPC latency, retransmits, packet drops, NIC queues, and interrupt placement. Kernel network observability helps identify whether latency is local compute or packet-path behavior.

## Advanced Extension

Compare this Netfilter hook with an XDP/eBPF approach in notes: where each runs, what metadata is available, what the performance tradeoffs are, and why production packet observability should usually start with eBPF.

## Production Review Questions

- Does the hook always return `NF_ACCEPT` in this beginner implementation?
- Is packet logging sampled enough for a busy host?
- Could parsing assume headers that are not present?
- Is the test isolated from production traffic?

## Study Points

- Netfilter hook registration
- IPv4 packet metadata
- sampling logs on hot paths
- accept-only observation
