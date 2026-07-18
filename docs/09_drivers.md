# 09 Drivers

Basic drivers:

- Keyboard
- Serial port
- Framebuffer
- Timer
- Disk

Each driver should expose a narrow kernel-facing API and hide hardware-specific
port or register details.
