# Hardware support policy

E-ONE OS will not claim universal hardware compatibility without evidence.

## Initial validation matrix

| Platform | Firmware | Status |
|---|---|---|
| QEMU x86-64 | UEFI | Planned |
| QEMU x86-64 | BIOS | Planned |
| Physical x86-64 PC | UEFI | Not tested |
| Physical x86-64 PC | Legacy BIOS | Not tested |
| ARM64 virtual machine | UEFI | Future |

## What gets recorded

For every tested machine, record CPU model and features, firmware mode, RAM, storage controller, graphics adapter, network adapter, input devices, boot result, and known limitations.

## Compatibility strategy

1. Establish repeatable QEMU tests.
2. Support common x86-64 firmware and virtual devices.
3. Add physical hardware based on documented device IDs and test access.
4. Design architecture-neutral kernel interfaces before beginning an ARM64 port.
