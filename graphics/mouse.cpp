namespace graphics {
struct MouseState {
    int x;
    int y;
    bool left_button;
    bool right_button;
};

static MouseState state{0, 0, false, false};

void update_mouse(int dx, int dy, bool left, bool right) {
    state.x += dx;
    state.y += dy;
    state.left_button = left;
    state.right_button = right;
}

MouseState mouse_state() {
    return state;
}
}
