#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct FileData {
    uint8_t* data;
    uint64_t size;
} FileData;

int main(int argc, char** argv) {
    if (argc == 1) {
        puts("usage: cbuild <filename>");
        return 1;
    }
    const char* filename = argv[1];
    return 0;
}
