CC ?= x86_64-elf-gcc
LD ?= x86_64-elf-ld
BUILD := build
CFLAGS := -std=gnu11 -O2 -Wall -Wextra -Werror -ffreestanding -fno-stack-protector -fno-pic -fno-pie -m64 -mno-red-zone -mcmodel=kernel -Iinclude
LDFLAGS := -nostdlib -z max-page-size=0x1000 -T linker/kernel.ld

.PHONY: all kernel clean toolchain-check
all: kernel

toolchain-check:
	@command -v $(CC) >/dev/null || (echo "Missing compiler: $(CC)"; exit 1)
	@command -v $(LD) >/dev/null || (echo "Missing linker: $(LD)"; exit 1)

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/entry.o: kernel/entry.c include/limine.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/e-one-kernel.elf: $(BUILD)/entry.o linker/kernel.ld
	$(LD) $(LDFLAGS) -o $@ $(BUILD)/entry.o

kernel: toolchain-check $(BUILD)/e-one-kernel.elf
	@echo "Kernel ELF built: $(BUILD)/e-one-kernel.elf"

clean:
	rm -rf $(BUILD)
