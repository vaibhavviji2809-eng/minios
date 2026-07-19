# QEMU

Primary development emulator.

```sh
make iso
qemu-system-x86_64 -cdrom build/MiniOS.iso
```

Future improvements:

- Add serial logging with `-serial stdio`.
- Add disk image boot tests.
- Add network device tests for Ethernet/ARP/IPv4/ICMP.
