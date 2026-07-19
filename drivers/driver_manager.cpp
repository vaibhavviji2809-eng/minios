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

constexpr unsigned MaxDrivers = 16;
static Driver registry[MaxDrivers];
static unsigned driver_count = 0;

bool register_driver(const Driver& driver) {
    if (driver_count >= MaxDrivers) {
        return false;
    }
    registry[driver_count++] = driver;
    return true;
}

void init_drivers() {
    for (unsigned i = 0; i < driver_count; ++i) {
        if (registry[i].init != nullptr) {
            registry[i].init();
        }
    }
}
}
