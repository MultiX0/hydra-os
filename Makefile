OBJECTS = loader.o kmain.o io.o fb.o serial.o gdt.o gdt_s.o idt.o idt_s.o keyboard.o shell.o snake.o notepad.o vars.o string.o switch.o heap.o lightsoff.o
CC = gcc
CFLAGS = -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector \
         -nostartfiles -nodefaultlibs -Wall -Wextra -Werror -c
LDFLAGS = -T link.ld -melf_i386
AS = nasm
ASFLAGS = -f elf

all: kernel.elf

kernel.elf: $(OBJECTS)
	ld $(LDFLAGS) $(OBJECTS) -o kernel.elf

hydra.img: kernel.elf
	qemu-img create -f raw hydra.img 5G
	sudo losetup -Pf hydra.img
	LOOP=$$(sudo losetup --show -Pf hydra.img) ; \
	sudo parted --script $$LOOP "mktable msdos" ; \
	sudo mkfs.vfat -F 32 $$LOOP ; \
	sudo mkdir -p /mnt/hydra ; \
	sudo mount $$LOOP /mnt/hydra ; \
	sudo grub-install --target=i386-pc --boot-directory=/mnt/hydra/boot --force $$LOOP ; \
	sudo cp ./kernel.elf /mnt/hydra/boot/kernel.elf ; \
	sudo cp ./grub.cfg /mnt/hydra/boot/grub/grub.cfg ; \
	sudo umount -l $$LOOP ; \
	sudo losetup -d $$LOOP ; \
	sync

run_qemu: hydra.img
	rm com1.out ; \
	touch com1.out ; \
	qemu-system-i386 -hda ./hydra.img -serial file:com1.out -m 1G -audiodev driver=pipewire,id=snd0

run_bochs: hydra.img
	rm bochslog.txt ; \
	touch bochslog.txt ; \
	rm com1.out ; \
	touch com1.out ; \
	bochs -f bochsrc.txt -q

gdt_s.o: gdt_asm.s
	$(AS) $(ASFLAGS) $< -o $@

idt_s.o: idt_asm.s
	$(AS) $(ASFLAGS) $< -o $@
	
%.o: %.c
	$(CC) $(CFLAGS) $< -o $@

%.o: %.s
	$(AS) $(ASFLAGS) $< -o $@

clean:
	rm -rf *.o kernel.elf hydra.img
	sudo rm -rf /mnt/hydra
