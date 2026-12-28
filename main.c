#include <stdio.h>

int main(const int argc, const char *argv[]) {
    if (argc != 1) {
        puts("Usage: ./chip8 <filename>.ch8");
        return 1;
    }

    return 0;
}
