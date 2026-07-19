#include <stddef.h>
#include <stdint.h>

namespace console {
constexpr size_t Width = 80;
constexpr size_t Height = 25;
static uint16_t* const vga = reinterpret_cast<uint16_t*>(0xb8000);
static size_t row = 0;
static size_t col = 0;
static uint8_t color = 0x0f;

static void put_at(char c, size_t x, size_t y) {
    vga[y * Width + x] = static_cast<uint16_t>(color) << 8 | c;
}

void clear() {
    for (size_t y = 0; y < Height; ++y) {
        for (size_t x = 0; x < Width; ++x) {
            put_at(' ', x, y);
        }
    }
    row = 0;
    col = 0;
}

void scroll() {
    for (size_t y = 1; y < Height; ++y) {
        for (size_t x = 0; x < Width; ++x) {
            vga[(y - 1) * Width + x] = vga[y * Width + x];
        }
    }
    for (size_t x = 0; x < Width; ++x) {
        put_at(' ', x, Height - 1);
    }
    row = Height - 1;
}

void put(char c) {
    if (c == '\n') {
        col = 0;
        ++row;
    } else {
        put_at(c, col, row);
        ++col;
        if (col >= Width) {
            col = 0;
            ++row;
        }
    }

    if (row >= Height) {
        scroll();
    }
}

void print(const char* text) {
    for (size_t i = 0; text[i] != '\0'; ++i) {
        put(text[i]);
    }
}
}

namespace drivers {
bool framebuffer_init() {
    console::clear();
    return true;
}
}
