/*
    clang_command:
        clang defertest.c -fdefer-ts
*/

// Requires Clang >= 22
#include <stddefer.h>
#include <stdio.h>
#include <stdlib.h>

void defer_test() {
    char* buffer = (char*)malloc(100);
    if (buffer == NULL) {
        perror("malloc");
        return;
    }
    puts("malloc buffer");
    defer {
        free(buffer);
        puts("free buffer");
    }
    puts("use buffer");
}

int main(int argc, char** argv) {
    defer_test();
    return 0;
}
