#!/bin/bash

#flags
g++ -Oz -flto \
-nostdinc++ -nostdinc -nostdlib -static \
-ffreestanding \
-fno-exceptions -fno-rtti \
-fno-threadsafe-statics \
-fno-builtin \
-fomit-frame-pointer \
-fno-stack-protector \
-fno-unwind-tables \
-fno-asynchronous-unwind-tables \
-fno-ident \
-ffunction-sections -fdata-sections \
./src/main.cpp \
-Wl,--gc-sections \
-Wl,--build-id=none \
-o ./io
#g++ -O3 -nostdinc++ -nostdinc -nostdlib -static -ffreestanding -fno-exceptions -fno-rtti -fno-threadsafe-statics ./src/main.cpp -o ./io