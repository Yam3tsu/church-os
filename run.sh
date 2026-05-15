#!/bin/sh

IMAGE=church_os

qemu-system-x86_64 \
    -hda $IMAGE \
	-serial stdio \
    -no-reboot \
    -s