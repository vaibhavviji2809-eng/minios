namespace graphics {
struct Rect {
    int x;
    int y;
    int width;
    int height;
};

unsigned create_window(Rect bounds);
void draw_windows();

void init_gui() {
    create_window({16, 16, 320, 200});
    draw_windows();
}
}
