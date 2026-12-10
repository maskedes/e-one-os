#include <stdint.h>
#include "limine.h"

/*
 * Limine enters the kernel with a valid x86-64 execution environment and
 * stack. Do not assume legacy VGA text memory is mapped; graphics output
 * will be implemented through the bootloader-provided framebuffer later.
 */

static void serial_init(void) {
    const uint16_t port = 0x3F8;
    __asm__ volatile ("outb %0, %1" : : "a"((uint8_t)0x00), "Nd"(port + 1));
    __asm__ volatile ("outb %0, %1" : : "a"((uint8_t)0x80), "Nd"(port + 3));
    __asm__ volatile ("outb %0, %1" : : "a"((uint8_t)0x03), "Nd"(port + 0));
    __asm__ volatile ("outb %0, %1" : : "a"((uint8_t)0x00), "Nd"(port + 1));
    __asm__ volatile ("outb %0, %1" : : "a"((uint8_t)0x03), "Nd"(port + 3));
    __asm__ volatile ("outb %0, %1" : : "a"((uint8_t)0xC7), "Nd"(port + 2));
    __asm__ volatile ("outb %0, %1" : : "a"((uint8_t)0x0B), "Nd"(port + 4));
}

static void serial_write(const char *s) {
    while (*s) {
        uint8_t ready;
        do {
            __asm__ volatile ("inb %1, %0" : "=a"(ready) : "Nd"((uint16_t)0x3FD));
        } while ((ready & 0x20) == 0);
        __asm__ volatile ("outb %0, %1" : : "a"(*s++), "Nd"((uint16_t)0x3F8));
    }
}

__attribute__((used, section(".limine_requests")))
static volatile LIMINE_BASE_REVISION(2);

__attribute__((used, section(".limine_requests")))
static volatile struct limine_framebuffer_request framebuffer_request = {
    .id = LIMINE_FRAMEBUFFER_REQUEST,
    .revision = 0,
    .response = 0
};

__attribute__((used, section(".limine_requests")))
static volatile struct limine_memmap_request memmap_request = {
    .id = LIMINE_MEMMAP_REQUEST,
    .revision = 0,
    .response = 0
};

__attribute__((used, section(".limine_requests_start")))
static volatile LIMINE_REQUESTS_START_MARKER;

__attribute__((used, section(".limine_requests_end")))
static volatile LIMINE_REQUESTS_END_MARKER;

void kmain(void) {
    serial_init();
    serial_write("\r\nE-ONE OS kernel starting...\r\n");
    serial_write("Architecture: x86-64\r\n");
    serial_write("Boot protocol: Limine\r\n");

    if (framebuffer_request.response != 0 &&
        framebuffer_request.response->framebuffer_count > 0) {
        serial_write("Framebuffer response received.\r\n");
    } else {
        serial_write("No framebuffer response; continuing in serial mode.\r\n");
    }

    if (memmap_request.response != 0) {
        serial_write("Memory map response received.\r\n");
    } else {
        serial_write("No memory map response received.\r\n");
    }

    serial_write("Kernel initialization milestone 0 reached.\r\n");
    for (;;) {
        __asm__ volatile ("hlt");
    }
}
