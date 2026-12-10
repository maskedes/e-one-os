# Languages and performance policy

E-ONE OS uses languages according to subsystem requirements. Adding more languages does not automatically make an operating system faster.

## Language roles

| Language | Intended role | Rationale |
|---|---|---|
| C | Initial kernel, low-level drivers, boot interfaces | Mature freestanding toolchain and predictable ABI |
| x86-64 Assembly | Entry stubs, interrupt/context switching, CPU-specific operations | Required for a small number of architecture-specific operations |
| Rust (`no_std`) | New memory-safe kernel components and selected drivers | Prevents many classes of memory-safety bugs; optimized native code |
| C++ (later, optional) | Selected user-space applications and services | Useful abstractions where runtime and binary-size costs are controlled |
| Python | Host-side build, test, and developer automation only | Not intended for the kernel or performance-critical runtime |

## Performance rules

- Benchmark before rewriting a subsystem.
- Use optimized release builds and inspect generated code and binary size.
- Keep interrupt handlers and hot paths small.
- Avoid heap allocation in early boot and interrupt context.
- Prefer simple data structures and explicit ownership.
- Rust and C can both produce fast native machine code; Rust is primarily being introduced for memory safety, not as a guaranteed speed upgrade.
- Keep the initial kernel small; do not add a language runtime to the boot image without a measured need.

## CMake and Make

CMake is the primary build configuration. The Makefile remains as a convenience wrapper, so `make kernel` delegates to the CMake preset.

## Rust integration status

The `rust/` directory is an isolated `no_std` library scaffold targeting `x86_64-unknown-none`. It is not linked into the kernel yet. C/Rust ABI boundaries, panic policy, memory ownership, and interrupt-safety rules must be reviewed before integration.
