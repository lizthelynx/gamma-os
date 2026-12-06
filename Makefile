# Author: LizTheLynx (lizthelynx@proton.me)
# Date: December 6, 2026
# License: MIT

ARCH:=i386

CC:=/mnt/mint/home/chloe/opt/cross/toolchains/i686-elf-16.1.0-Linux-x86_64/bin/i686-elf-gcc
QEMU:=qemu-system-i386
NASM:=nasm

CFLAGS:=-Wall -Wextra -g -MMD -MP -ffreestanding --save-temps
CPPFLAGS:=-Ikernel/include
LDFLAGS:=-nostdlib -T linker.ld
QEMUFLAGS:=
NASMFLAGS:=-f elf32 -g

CSRCS:=$(shell find kernel/ kernel/arch/$(ARCH) -name '*.c')
ASRCS:=$(shell find kernel/ kernel/arch/$(ARCH) -name '*.asm')
OBJS:=$(patsubst %.c, build/%.o, $(CSRCS)) $(patsubst %.asm, build/%.o, $(ASRCS))
DEPS:=$(OBJS:%.o=%.d)

KERNEL:=build/gamma.kernel

all: kernel

kernel: $(KERNEL)

$(KERNEL): $(OBJS)
	$(CC) $(CFLAGS) $(CPPFLAGS) $(LDFLAGS) -o $@ $^

build/%.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c -o $@ $<

build/%.o: %.asm
	mkdir -p $(dir $@)
	$(NASM) $(NASMFLAGS) -o $@ $<

clean:
	rm -rf build/

qemu: all
	$(QEMU) $(QEMUFLAGS) -kernel $(KERNEL)

-include $(DEPS)
