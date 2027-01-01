#include "xf_utf8.h"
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

int main(int argc, char** argv) {
    setup();
    xf_codepoint_to_utf8_test();
    xf_utf8_to_codepoint_test();
    xf_is_utf8_bom_test();
    half_block_test();
    return 0;
}
