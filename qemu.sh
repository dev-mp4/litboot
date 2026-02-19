set -e

dd if=/dev/zero of=disk.img bs=1M count=256

qemu-system-riscv64 \
  -machine virt \
  -m 2G \
  -smp 4 \
  -device virtio-gpu-pci \
  -device virtio-keyboard-pci \
  -device virtio-mouse-pci \
  -device virtio-blk-pci,drive=hd0 \
  -drive file=disk.img,format=raw,if=none,id=hd0 \
  -nographic \
  -kernel build/boot.elf