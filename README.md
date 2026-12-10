# E-ONE OS

**E-ONE OS** is an independent operating-system project. It is not a Linux distribution or a re-skinned existing desktop environment.

> Current status: early development. The repository contains the initial x86-64 kernel scaffold; it is not yet a daily-use operating system.

## Project goals

- Build an independent kernel and user-space from source.
- Start with x86-64 PCs and virtual machines; expand to ARM64 after the first stable platform.
- Keep the distributable ISO at or below **200 MB** through measured release builds.
- Develop a modular driver, memory, filesystem, graphics, networking, and application architecture.
- Make hardware support explicit and testable rather than claiming universal compatibility.

## First milestone

Boot a small x86-64 kernel in QEMU using the Limine boot protocol, initialize the serial console, and print an E-ONE OS startup message. The bootloader is a boot component; the kernel and operating-system services are developed by this project.

## Repository layout

- `boot/` — boot protocol requests and boot configuration
- `kernel/` — kernel entry point and early initialization
- `include/` — shared kernel headers
- `linker/` — kernel linker script
- `docs/` — architecture, build, and hardware-support notes
- `scripts/` — local build and ISO helper scripts

## Build status

The first scaffold targets x86-64 and uses a freestanding C toolchain. See [docs/BUILD.md](docs/BUILD.md). A successful compiler build is not yet proof of a bootable ISO; QEMU boot validation is a separate acceptance test.

## Hardware support policy

No operating system can honestly guarantee compatibility with every machine. E-ONE OS will publish a tested hardware matrix covering CPU architecture, firmware mode, storage, graphics, network, and input devices. Initial development and automated tests use QEMU.

## License

The project is licensed under the MIT License. Third-party bootloader components and future dependencies retain their own licenses; see [THIRD_PARTY.md](THIRD_PARTY.md).
