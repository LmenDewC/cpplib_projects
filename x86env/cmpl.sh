#!/bin/bash
clang++-22 \
	--target=x86_64-linux-musl \
	-ffreestanding \
	-fno-exceptions \
	-fno-rtti \
	-fno-stack-protector \
	-c ./src/main.cpp -o ./x86env/io.o
clang++-22 --target=x86_64-linux-musl -ffreestanding -fno-stack-protector -c ./x86env/entry.cpp -o ./x86env/entry.o
ld.lld -m elf_x86_64 -static -e _start ./x86env/entry.o ./x86env/io.o -o ./x86env/io
qemu-x86_64 ./x86env/io