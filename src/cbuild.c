#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct FileData {
    bool is_valid;
    uint8_t* data;
    uint64_t size;
} FileData;

static FileData read_file_data(const char* filename) {
    FileData result = {};
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        perror("fopen");
        return result;
    }
    int status = fseek(file, 0, SEEK_END);
    if (status != 0) {
        fclose(file);
        perror("fseek");
        return result;
    }
    long size = ftell(file);
    if (size < 0) {
        fclose(file);
        perror("ftell");
        return result;
    }
    rewind(file);
    size_t buffer_size = (size_t)size;
    if (buffer_size > 0) {
        uint8_t* buffer = (uint8_t*)malloc(buffer_size);
        if (buffer == NULL) {
            fclose(file);
            perror("malloc");
            return result;
        }
        size_t count = fread(buffer, 1, buffer_size, file);
        if (count < buffer_size) {
            fclose(file);
            free(buffer);
            perror("fread");
            return result;
        }
        result.data = buffer;
    }
    fclose(file);
    result.is_valid = true;
    result.size = buffer_size;
    return result;
}

int main(int argc, char** argv) {
    if (argc == 1) {
        puts("usage: cbuild <filename>");
        return 1;
    }
    const char* filename = argv[1];
    FileData file_data = read_file_data(filename);
    if (file_data.is_valid) {
        if (file_data.size > 0) {
            const char* str = (char*)file_data.data;
            free(file_data.data);
        }
    }
    return 0;
}
