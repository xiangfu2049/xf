/*
    output_name:
        utf8cc
    header_files:
        xf_utf8.h
    source_files:
        xf_utf8.c
        utf8cc.c
    cc_command:
        cc utf8cc.c xf_utf8.c -o utf8cc -std=c23
*/

#include "xf_utf8.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ENCODING_UNKNOWN 0
#define ENCODING_UTF8 1
#define ENCODING_UTF8_BOM 2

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
    int byte_count = (int)size;
    int utf8_char_count = 0;
    bool utf8_bom_detected = false;
    size_t index = 0;
    while (index < count) {
        XFCodePoint cp = xf_utf8_to_codepoint(buffer + index, count - index);
        if (cp.len < 1) {
            utf8_char_count = -1;
            break;
        }
        if (index == 0 && cp.codepoint == 65279) {
            utf8_bom_detected = true;
        } else {
            utf8_char_count += 1;
        }
        index += cp.len;
    }
    int encoding = 0;
    const char* encoding_str = "";
    if (utf8_char_count > 0) {
        if (!utf8_bom_detected) {
            encoding = ENCODING_UTF8;
            encoding_str = "UTF-8";
        } else {
            encoding = ENCODING_UTF8_BOM;
            encoding_str = "UTF-8 with BOM";
        }
    } else {
        encoding = ENCODING_UNKNOWN;
        encoding_str = "Unknown";
    }
    printf("Encoding of <%s>: %s\n", filename, encoding_str);
    printf("Byte count of <%s>: %d\n", filename, byte_count);
    printf("UTF-8 character count of <%s>: %d\n", filename, utf8_char_count);
    free(buffer);
    fclose(file);
    return 0;
}
