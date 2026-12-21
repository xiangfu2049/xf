#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct FileData {
    bool is_valid;
    uint8_t* data;
    uint64_t size;
} FileData;

FileData read_file_data(const char* filename) {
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
    return 0;
}
