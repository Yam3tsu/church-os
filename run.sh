#!/bin/sh

#IMAGE=loader.bin
IMAGE=church_os

# !!! forward COM1 to stdio
# qemu-system-x86_64 \
# 	-no-reboot \
# 	-nographic \
# 	-monitor none \
# 	-hda $IMAGE \
# 	-chardev stdio,id=char0,mux=on \
#   	-serial chardev:char0 \
# 	-no-reboot \
# 	-s


qemu-system-x86_64 \
    -hda $IMAGE \
	-serial stdio \
    -no-reboot \
    -s