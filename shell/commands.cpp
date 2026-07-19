namespace console {
void clear();
void print(const char* text);
}

namespace shell {
static bool equals(const char* a, const char* b) {
    unsigned i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return false;
        }
        ++i;
    }
    return a[i] == b[i];
}

void run_command(const char* command) {
    if (equals(command, "help")) {
        console::print("help ls cat echo clear ps meminfo uptime\n");
        console::print("mkdir rm touch cp mv kill top grep\n");
    } else if (equals(command, "clear")) {
        console::clear();
    } else if (equals(command, "mkdir")) {
        console::print("mkdir: filesystem write support pending\n");
    } else if (equals(command, "rm")) {
        console::print("rm: filesystem write support pending\n");
    } else if (equals(command, "touch")) {
        console::print("touch: filesystem write support pending\n");
    } else if (equals(command, "cp") || equals(command, "mv")) {
        console::print("file copy/move support pending\n");
    } else if (equals(command, "kill")) {
        console::print("kill: process signals pending\n");
    } else if (equals(command, "top")) {
        console::print("top: live process view pending\n");
    } else if (equals(command, "grep")) {
        console::print("grep: text search pending\n");
    }
}
}
