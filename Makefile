all: myos.iso

kernel.bin:
	nasm -f elf32 src/multiboot.s -o multiboot.o
	gcc -m32 -ffreestanding -c src/kernel.c -o kernel.o
	ld -m elf_i386 -T linker.ld multiboot.o kernel.o -o kernel.bin
	cp kernel.bin iso/boot/kernel.bin

myos.iso: kernel.bin
	grub-mkrescue -o myos.iso iso

clean:
	rm -f *.o *.bin myos.iso