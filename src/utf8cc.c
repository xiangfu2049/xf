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
    if (buffer_size == 0) {
        fclose(file);
        printf("<%s> is an empty file\n", filename);
        return 1;
    }
    char* buffer = (char*)malloc(buffer_size);
    if (buffer == NULL) {
        fclose(file);
        perror("malloc");
        return 1;
    }
    size_t count = fread(buffer, 1, buffer_size, file);
    int utf8_char_count = 0;
    size_t index = 0;
    while (index < count) {
        CodePoint cp = xf_next_codepoint(buffer + index, count - index);
        if (cp.len < 1) {
            utf8_char_count = -1;
            break;
        }
        utf8_char_count += 1;
        index += cp.len;
    }
    printf("UTF-8 character count of <%s>: %d\n", filename, utf8_char_count);
    free(buffer);
    fclose(file);
    return 0;
}
