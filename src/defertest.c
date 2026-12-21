/*
    clang_command:
        clang defertest.c -fdefer-ts
*/

// Requires Clang >= 22
#include <stddefer.h>
#include <stdio.h>
#include <stdlib.h>

static void defer_test() {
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

static void defer_test2() {
    printf("<p>");
    defer printf("</p>\n");
    defer printf("hello");
    // output: <p>hello</p>
}

int main(int argc, char** argv) {
    defer_test();
    defer_test2();
    return 0;
}
