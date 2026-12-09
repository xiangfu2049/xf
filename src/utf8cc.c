#include "xf_utf8.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char** argv) {
    if (argc == 1) {
        puts("usage: utf8cc <filename>");
        return 1;
    }
    const char* filename = argv[1];
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        perror("fopen");
        return 1;
    }
    int result = fseek(file, 0, SEEK_END);
    if (result != 0) {
        fclose(file);
        perror("fseek");
        return 1;
    }
    long size = ftell(file);
    if (size < 0) {
        fclose(file);
        perror("ftell");
        return 1;
    }
    rewind(file);
    size_t buffer_size = (size_t)size;
    char* buffer = (char*)malloc(buffer_size);
    if (buffer == NULL) {
        fclose(file);
        perror("malloc");
        return 1;
    }
    size_t count = fread(buffer, 1, buffer_size, file);
    for (size_t i = 0; i < count; i++) {
    }
    free(buffer);
    return 0;
}
