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

static void xf_next_codepoint_test() {
    int codepoint = 128516;
    const char* buf = "😄";
    size_t len = strlen(buf);
    XFCodePoint cp = xf_utf8_to_codepoint(buf, len);
    if (cp.codepoint == codepoint) {
        printf("codepoint of %s is %d\n", buf, cp.codepoint);
    } else {
        printf("ERROR: xf_next_codepoint\n");
    }
}

static void xf_is_utf8_bom_test() {
    int codepoint = 65279;
    XFUTF8Char c = xf_codepoint_to_utf8(codepoint);
    bool result = xf_is_utf8_bom(c.buf, c.len);
    if (result) {
        printf("codepoint %d is UTF-8 BOM\n", codepoint);
    } else {
        printf("ERROR: xf_is_utf8_bom\n");
    }
}

static void half_block_test() {
    XFUTF8Char upper_half_block = xf_codepoint_to_utf8(9600);
    XFUTF8Char lower_half_block = xf_codepoint_to_utf8(9604);
    printf("%s%s\n", upper_half_block.buf, lower_half_block.buf);
}

int main(int argc, char** argv) {
    setup();
    xf_next_codepoint_test();
    xf_is_utf8_bom_test();
    half_block_test();
    return 0;
}
