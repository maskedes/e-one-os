# Architecture overview

## Design rule

E-ONE OS owns its kernel, system interfaces, services, and native applications. It may use a bootloader such as Limine to enter the kernel, but it is not based on Linux, BSD, or another operating-system kernel.

## Initial platform

- CPU mode: x86-64 long mode
- Boot interface: Limine protocol
- Kernel language: freestanding C, with assembly introduced where hardware setup requires it
- Output during bring-up: COM1 serial port
- Test environment: QEMU

## Kernel boundaries

Planned subsystems are separated behind narrow interfaces:

1. Boot information — validate bootloader responses and copy data needed after boot.
2. Physical memory — manage usable physical page frames.
3. Virtual memory — own page tables and kernel address-space policy.
4. Interrupts — exception, interrupt, and timer dispatch.
5. Scheduling — threads, context switching, and synchronization.
6. Device model — enumerate buses and attach drivers.
7. VFS and block I/O — common interfaces independent of a specific filesystem or disk.
8. System calls — controlled boundary between user programs and kernel services.

## Early safety constraints

- Never dereference a bootloader response without checking its pointer and revision.
- Never assume a physical address is directly accessible as a virtual address.
- Do not assume VGA text memory exists or is mapped.
- Keep interrupt handlers short and defer work where possible.
- Validate all lengths and address ranges from firmware and bootloader data.
- Keep hardware-specific code behind driver interfaces.

## Boot handoff

The initial entry point is `kmain`. Limine is responsible for the x86-64 handoff and initial stack. The kernel must validate the protocol responses before using framebuffer or memory-map data. The current scaffold only reports whether those responses are present; it does not yet initialize a memory manager or display driver.
