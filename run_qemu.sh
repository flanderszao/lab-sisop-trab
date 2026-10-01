#!/bin/bash
cd /home/diegomello/lab-sisop

exec qemu-system-i386 -M pc \
  -kernel buildroot/output/images/bzImage \
  -drive file=buildroot/output/images/rootfs.ext2,if=ide,format=raw \
  -drive file=buildroot/sdb.bin,if=ide,format=raw \
  -nographic \
  -append "console=ttyS0 root=/dev/sda rw"
