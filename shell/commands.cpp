namespace console {
void clear();
void print(const char* text);
}

namespace shell {
void run_command(const char* command) {
    if (command[0] == 'h') {
        console::print("help ls cat echo clear ps meminfo uptime\n");
    }
}
}
