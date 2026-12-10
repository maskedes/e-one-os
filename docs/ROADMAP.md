# Roadmap

## Phase 0 — Repository and toolchain
- [x] Create public source repository
- [x] Add x86-64 freestanding kernel scaffold
- [ ] Verify reproducible kernel compilation in CI

## Phase 1 — First boot
- [ ] Pin and integrate Limine bootloader
- [ ] Build BIOS and UEFI bootable ISO
- [ ] Boot in QEMU and verify serial startup output
- [ ] Publish the first tested ISO and checksum

## Phase 2 — Kernel foundations
- [ ] Parse and validate bootloader memory map
- [ ] Physical page-frame allocator
- [ ] Virtual memory manager
- [ ] Interrupt descriptor table and exception handlers
- [ ] Kernel heap allocator
- [ ] Timer and scheduler foundations

## Phase 3 — Device and storage
- [ ] PCI enumeration
- [ ] Serial, keyboard, and basic display drivers
- [ ] Block-device interface
- [ ] Initial read-only filesystem, then writable filesystem

## Phase 4 — User space
- [ ] System-call boundary
- [ ] Process and thread model
- [ ] ELF application loader
- [ ] Basic shell and native utilities

## Phase 5 — Desktop and network
- [ ] Graphics mode and compositor
- [ ] Input stack
- [ ] Ethernet and TCP/IP foundations
- [ ] Package and application format

## Compatibility expansion
- [ ] Publish a QEMU-tested x86-64 matrix
- [ ] Add selected physical PC hardware
- [ ] Design ARM64 port after x86-64 boot and kernel interfaces stabilize

## Release-size budget
The release ISO target is <= 200 MB. Every release pipeline must report the final ISO size and fail if it exceeds the budget. Source repository size is not part of this limit.
