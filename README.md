# Litboot

## A simple, tiny, bloatless and easy to use open-source specification and firmware to boot OS from disk on RISC-V platforms, designed to replace bloated UEFI.

### Building

Before building project, make sure you're in a UNIX-like environment(Linux recommended)

Install `clang, LLVM linker, make` and run `make all` to build project.

### Running

To test firmware on an emulator, install QEMU riscv64 version and either run `qemu.sh` script or boot system with `-kernel` flag and boot file, located at `build/boot.elf`, note that currently only OpenSBI boot is supported.

### Features

Supported and planned features:
- PCI
  - [x] VirtIO block device(WIP)
  - [x] VirtIO keyboard(WIP)
  - [x] VirtIO GPU framebuffer(WIP)
  - [ ] NVMe disk
- [ ] VirtIO SCSI device
- [ ] AHCI disk