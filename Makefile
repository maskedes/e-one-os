BUILD_DIR ?= build
CMAKE ?= cmake
PRESET ?= x86_64

.PHONY: all configure kernel clean
all: kernel

configure:
	$(CMAKE) --preset $(PRESET)

kernel: configure
	$(CMAKE) --build $(BUILD_DIR) --target kernel

clean:
	$(CMAKE) -E rm -rf $(BUILD_DIR)
