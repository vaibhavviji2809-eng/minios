#include <stdint.h>

namespace graphics {
struct Rect {
    int x;
    int y;
    int width;
    int height;
};

struct Window {
    unsigned id;
    Rect bounds;
    bool visible;
};

static Window windows[16];
static unsigned window_count = 0;

unsigned create_window(Rect bounds) {
    if (window_count >= 16) {
        return 0;
    }

    unsigned id = window_count + 1;
    windows[window_count] = {id, bounds, true};
    ++window_count;
    return id;
}

void draw_windows() {
    for (unsigned i = 0; i < window_count; ++i) {
        (void)windows[i];
    }
}
}
