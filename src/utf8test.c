/*
    output_name:
        utf8test
    header_files:
        xf_utf8.h
    source_files:
        xf_utf8.c
        utf8test.c
*/

#include "xf_utf8.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#include <Windows.h>
#endif

static void setup() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
}

static void xf_codepoint_to_utf8_test() {
    uint32_t codepoint = 128516;
    XFUTF8Char ch = xf_codepoint_to_utf8(codepoint);
    printf("utf8 of %u is %s\n", codepoint, ch.buf);
}

static void xf_utf8_to_codepoint_test() {
    const char* buf = "😄";
    size_t len = strlen(buf);
    XFCodePoint cp = xf_utf8_to_codepoint(buf, len);
    printf("codepoint of %s is %u\n", buf, cp.codepoint);
}

static void xf_is_utf8_bom_test() {
    uint32_t codepoint = 65279;
    XFUTF8Char ch = xf_codepoint_to_utf8(codepoint);
    bool is_utf8_bom = xf_is_utf8_bom(ch.buf, ch.len);
    if (is_utf8_bom) {
        printf("codepoint %u is UTF-8 BOM\n", codepoint);
    } else {
        printf("codepoint %u is not UTF-8 BOM\n", codepoint);
    }
}

static void half_block_test() {
    XFUTF8Char upper_half_block = xf_codepoint_to_utf8(9600);
    XFUTF8Char lower_half_block = xf_codepoint_to_utf8(9604);
    printf("%s%s\n", upper_half_block.buf, lower_half_block.buf);
}

static void invalid_utf8_test() {
    char buf2[2] = {
        0b11000000,
        0b10000000
    };
    char buf3[3] = {
        0b11100000,
        0b10000000,
        0b10000000
    };
    char buf4[4] = {
        0b11110000,
        0b10000000,
        0b10000000,
        0b10000000
    };
    XFCodePoint cp2 = xf_utf8_to_codepoint(buf2, sizeof(buf2));
    XFCodePoint cp3 = xf_utf8_to_codepoint(buf3, sizeof(buf3));
    XFCodePoint cp4 = xf_utf8_to_codepoint(buf4, sizeof(buf4));
    assert(cp2.len == 0);
    assert(cp3.len == 0);
    assert(cp4.len == 0);
}

int main(int argc, char** argv) {
    setup();
    xf_codepoint_to_utf8_test();
    xf_utf8_to_codepoint_test();
    xf_is_utf8_bom_test();
    half_block_test();
    invalid_utf8_test();
    return 0;
}
