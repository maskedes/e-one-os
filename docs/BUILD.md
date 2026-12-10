# Build guide

## Current target

The initial target is x86-64 under the Limine boot protocol. The kernel is freestanding C and does not depend on a host operating-system kernel.

## Required tools

- CMake 3.20 or newer
- Ninja
- GNU Make (optional wrapper)
- x86_64-elf-gcc, or x86_64-linux-gnu-gcc with freestanding support
- matching binutils

A cross-compiler is preferred because it avoids accidentally linking host headers and libraries into the kernel.

## Compile the kernel

From the repository root:

```sh
cmake --preset x86_64
cmake --build build --target kernel
```

Or:

```sh
make kernel
```

Expected output: `build/e-one-kernel.elf`.

## Rust component (separate check)

Install the stable Rust toolchain and target:

```sh
rustup toolchain install stable
rustup target add x86_64-unknown-none
cargo check --manifest-path rust/Cargo.toml --target x86_64-unknown-none
```

The Rust library is not linked into the kernel yet.

## Boot testing (next integration step)

A bootable image additionally requires a pinned Limine release, its BIOS/UEFI boot files, xorriso, and QEMU. Those files are not vendored in this initial commit. ISO creation and automated QEMU smoke tests will follow after kernel compilation is verified.

## Windows

The recommended first development environment on Windows is WSL2 with CMake, Ninja, the x86-64 cross-toolchain, Rust, and QEMU.
