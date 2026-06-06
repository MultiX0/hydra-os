OBJECTS = loader.o kmain.o io.o fb.o serial.o gdt.o gdt_s.o idt.o idt_s.o keyboard.o shell.o snake.o notepad.o vars.o string.o switch.o
CC = gcc
CFLAGS = -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector \
         -nostartfiles -nodefaultlibs -Wall -Wextra -Werror -c
LDFLAGS = -T link.ld -melf_i386
AS = nasm
ASFLAGS = -f elf

all: kernel.elf

kernel.elf: $(OBJECTS)
	ld $(LDFLAGS) $(OBJECTS) -o kernel.elf

hydra.iso: kernel.elf
	cp kernel.elf iso/boot/kernel.elf
	grub-mkrescue -o hydra.iso iso

run: hydra.iso
	rm com1.out
	touch com1.out
	qemu-system-i386 -cdrom hydra.iso -serial file:com1.out -m 1G -display sdl

gdt_s.o: gdt_asm.s
	$(AS) $(ASFLAGS) $< -o $@

idt_s.o: idt_asm.s
	$(AS) $(ASFLAGS) $< -o $@

%.o: %.c
	$(CC) $(CFLAGS) $< -o $@

%.o: %.s
	$(AS) $(ASFLAGS) $< -o $@

clean:
	rm -rf *.o kernel.elf hydra.iso
