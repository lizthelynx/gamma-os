# Author: LizTheLynx (lizthelynx@proton.me)
# Date: December 6, 2026
# License: MIT

ARCH:=i386

CC:=i686-elf-gcc
GDB:=i686-elf-gdb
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

debug-qemu: all
	$(QEMU) $(QEMUFLAGS) -kernel $(KERNEL) -s -S &
	$(GDB) $(GDBFLAGS) -ex "target remote localhost:1234" -ex "symbol-file $(KERNEL)"

-include $(DEPS)
