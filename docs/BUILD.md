# Build guide

## Current target

The initial target is x86-64 under the Limine boot protocol. The kernel is freestanding C and does not depend on a host operating-system kernel.

## Toolchain

Install:
- GNU Make
- an x86_64-elf GCC cross-compiler
- an x86_64-elf binutils linker

The project deliberately uses a cross-compiler so host headers and libraries are not accidentally linked into the kernel.

## Compile the kernel

From the repository root:

```sh
make clean
make kernel
```

Expected output: `build/e-one-kernel.elf`.

## Boot testing (next integration step)

A bootable image additionally requires a pinned Limine release, its BIOS/UEFI boot files, xorriso, and QEMU. Those files are not vendored in this initial commit. The ISO creation script and automated QEMU smoke test will be added after the first kernel compile is verified.

## Windows

The recommended first development environment on Windows is WSL2 with the required cross-toolchain and QEMU packages. Native Windows build instructions will be added later.
