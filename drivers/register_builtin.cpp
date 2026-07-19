namespace drivers {
enum class DriverType {
    Keyboard,
    Disk,
    Network,
    Framebuffer,
    Timer,
};

struct Driver {
    const char* name;
    DriverType type;
    bool (*init)();
};

bool register_driver(const Driver& driver);
bool keyboard_init();
bool disk_init();
bool network_init();
bool framebuffer_init();
bool timer_init();

void register_builtin_drivers() {
    register_driver({"keyboard", DriverType::Keyboard, keyboard_init});
    register_driver({"disk", DriverType::Disk, disk_init});
    register_driver({"network", DriverType::Network, network_init});
    register_driver({"framebuffer", DriverType::Framebuffer, framebuffer_init});
    register_driver({"timer", DriverType::Timer, timer_init});
}
}
