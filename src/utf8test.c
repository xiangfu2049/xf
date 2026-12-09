#include "xf_utf8.h"
#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#include <Windows.h>
#endif

void setup() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
}

void xf_next_codepoint_test() {
    int codepoint = 128516;
    const char* buf = "😄";
    size_t len = strlen(buf);
    CodePoint cp = xf_next_codepoint(buf, len);
    if (cp.codepoint == codepoint) {
        printf("codepoint of %s: %d\n", buf, cp.codepoint);
    } else {
        printf("ERROR: xf_next_codepoint\n");
    }
}

int main(int argc, char** argv) {
    setup();
    xf_next_codepoint_test();
    return 0;
}
