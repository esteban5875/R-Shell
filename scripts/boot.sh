#!/bin/sh

#Runs inside image

set -eu

B=/tmp/build
rm -rf "$B"
mkdir -p "$B/out" "$B/rootfs/dev" "$B/rootfs/proc" "$B/rootfs/sys"

# Build static musl shell into /tmp (the project is mounted read-only)
make OBJDIR="$B/out" shell

# Make it PID 1
cp "$B/out/main" "$B/rootfs/init"
mknod -m 600 "$B/rootfs/dev/console" c 5 1
(cd "$B/rootfs" && find . | cpio -o -H newc --quiet | gzip) > "$B/initramfs.cpio.gz"

# Boot it
set -- /boot/vmlinuz-*
KERNEL=$1
ACCEL=""
[ -w /dev/kvm ] && ACCEL="-enable-kvm -cpu host"

exec qemu-system-x86_64 $ACCEL -m 512M -nographic -no-reboot \
  -kernel "$KERNEL" -initrd "$B/initramfs.cpio.gz" \
  -append "console=ttyS0 panic=1"