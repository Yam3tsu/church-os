#!/bin/sh

#IMAGE=loader.bin
IMAGE=church_os

# !!! forward all COM1-COM4 to stdio
qemu-system-i386 \
	-no-reboot \
	-nographic \
	-monitor none \
	-hda $IMAGE \
	-chardev stdio,id=char0,mux=on \
  	-serial chardev:char0 \
	-no-reboot \
	-s
  	# -serial chardev:char0 \
  	# -serial chardev:char0 \
  	# -serial chardev:char0 \
	# -s 
