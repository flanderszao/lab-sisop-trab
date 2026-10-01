#!/bin/sh

set -u
set -e

# Add a console on tty1
if [ -e ${TARGET_DIR}/etc/inittab ]; then
    grep -qE '^tty1::' ${TARGET_DIR}/etc/inittab || \
	sed -i '/GENERIC_SERIAL/a\
tty1::respawn:/sbin/getty -L  tty1 0 vt100 # QEMU graphical window' ${TARGET_DIR}/etc/inittab
fi

# Compiler detection (support both uclibc and gnu names)
BUILDROOT_DIR=$BASE_DIR/..
if [ -f $BUILDROOT_DIR/output/host/bin/i686-buildroot-linux-uclibc-gcc ]; then
    COMPILER=$BUILDROOT_DIR/output/host/bin/i686-buildroot-linux-uclibc-gcc
elif [ -f $BUILDROOT_DIR/output/host/bin/i686-buildroot-linux-gnu-gcc ]; then
    COMPILER=$BUILDROOT_DIR/output/host/bin/i686-buildroot-linux-gnu-gcc
else
    COMPILER=$(ls $BUILDROOT_DIR/output/host/bin/*-gcc 2>/dev/null | grep -v ccache | head -n 1)
fi

# Compile the syscall_test.c
if [ -f "$BUILDROOT_DIR/custom-scripts/syscall_test.c" ]; then
    mkdir -p $TARGET_DIR/bin
    $COMPILER -o $TARGET_DIR/bin/syscall_test $BUILDROOT_DIR/custom-scripts/syscall_test.c
fi

# Compile test_sstf.c
if [ -f "$BUILDROOT_DIR/custom-scripts/test_sstf.c" ]; then
    mkdir -p $TARGET_DIR/bin
    $COMPILER -o $TARGET_DIR/bin/test_sstf $BUILDROOT_DIR/custom-scripts/test_sstf.c
fi

# Copy init scripts
if [ -f "$BUILDROOT_DIR/custom-scripts/S41network-config" ]; then
    cp -f $BUILDROOT_DIR/custom-scripts/S41network-config $TARGET_DIR/etc/init.d/
    chmod +x $TARGET_DIR/etc/init.d/S41network-config
fi

if [ -f "$BUILDROOT_DIR/custom-scripts/S50hello" ]; then
    cp -f $BUILDROOT_DIR/custom-scripts/S50hello $TARGET_DIR/etc/init.d/
    chmod +x $TARGET_DIR/etc/init.d/S50hello
fi

# Compile external kernel modules
if [ -d "$BUILDROOT_DIR/modules/hello" ]; then
    make -C $BUILDROOT_DIR/modules/hello/ || true
fi
if [ -d "$BUILDROOT_DIR/modules/simple_driver" ]; then
    make -C $BUILDROOT_DIR/modules/simple_driver/ || true
fi
if [ -d "$BUILDROOT_DIR/modules/xtea_driver" ]; then
    make -C $BUILDROOT_DIR/modules/xtea_driver/ || true
fi

