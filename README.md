# E-ONE OS

**E-ONE OS** is an independent operating-system project. It is not a Linux distribution or a re-skinned existing desktop environment.

> Current status: early development. The repository contains an x86-64 kernel scaffold and build-system foundations; it is not yet a daily-use operating system.

## Project goals

- Build an independent kernel and user-space from source.
- Start with x86-64 PCs and virtual machines; expand to ARM64 after the first stable platform.
- Keep the distributable ISO at or below **200 MB** through measured release builds.
- Develop modular driver, memory, filesystem, graphics, networking, and application architecture.
- Make hardware support explicit and testable rather than claiming universal compatibility.

## Technology stack

- **C** for the initial freestanding kernel and low-level drivers.
- **x86-64 Assembly** for architecture-specific entry, interrupt, and context-switch code.
- **Rust `no_std`** for selected kernel components where memory safety is valuable.
- **CMake** as the primary build system, with Make as a convenience wrapper.
- Python only for host-side development and test automation, not kernel runtime.

Adding Rust is not assumed to make code faster than C. Both can produce optimized native machine code; Rust is being introduced primarily for memory safety.

## First milestone

Boot a small x86-64 kernel in QEMU using the Limine boot protocol, initialize the serial console, and print an E-ONE OS startup message.

## Build

Install CMake, Ninja, and an x86-64 freestanding-capable GCC toolchain. Then run:

```sh
cmake --preset x86_64
cmake --build build --target kernel
```

Or use the Make wrapper:

```sh
make kernel
```

See [docs/BUILD.md](docs/BUILD.md) and [docs/LANGUAGES.md](docs/LANGUAGES.md).

## Hardware support policy

No operating system can honestly guarantee compatibility with every machine. E-ONE OS will publish a tested hardware matrix covering CPU architecture, firmware mode, storage, graphics, network, and input devices. Initial development and automated tests use QEMU.

## License

The project is licensed under the MIT License. Third-party bootloader components and future dependencies retain their own licenses; see [THIRD_PARTY.md](THIRD_PARTY.md).
