#![no_std]

// Rust kernel-core primitives. Keep this crate allocation-free and independent
// of the host operating system. Hardware access and allocator integration are
// added only after the kernel memory and interrupt interfaces are established.

/// Returns the kernel-core ABI version for early C/Rust integration checks.
#[no_mangle]
pub extern "C" fn eone_rust_core_abi_version() -> u32 {
    1
}

/// A checked half-open physical memory range [start, end).
#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub struct PhysicalRange {
    pub start: u64,
    pub end: u64,
}

impl PhysicalRange {
    pub const fn new(start: u64, length: u64) -> Option<Self> {
        match start.checked_add(length) {
            Some(end) if length > 0 => Some(Self { start, end }),
            _ => None,
        }
    }

    pub const fn length(self) -> u64 {
        self.end - self.start
    }

    pub const fn contains(self, address: u64) -> bool {
        address >= self.start && address < self.end
    }
}
