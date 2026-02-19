# LithiumOS

## A small and lightweight 64-bit RISC-V OS, written in C

### Building

Before building project, make sure you're in a UNIX-like environment(Linux recommended)

Install `clang, LLVM linker, make` and run `make all` to build project.

### Running

To test OS on an emulator, install QEMU riscv64 version and either run `qemu.sh` script or boot system with `-kernel` flag and boot file, note that currently only OpenSBI boot is supported.