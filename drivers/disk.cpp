namespace drivers {
bool disk_init() {
    return true;
}

int disk_read_sector(unsigned, void*) {
    return 0;
}
}
