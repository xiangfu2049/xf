#include "xf_print.h"
#include <stdio.h>

#ifdef _WIN32
#include <Windows.h>
#endif

void xf_print_buf(const char* buf, size_t len) {
#ifdef _WIN32
    BOOL ok = FALSE;
    UINT cp = GetConsoleOutputCP();
    if (cp != CP_UTF8) {
        ok = SetConsoleOutputCP(CP_UTF8);
    }
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    const void* buffer = (const void*)buf;
    DWORD buffer_size = (DWORD)len;
    DWORD written = 0;
    ok = WriteConsoleA(output, buffer, buffer_size, &written, NULL);
#endif
}

void xf_reset_style() {
}

void xf_set_bg_idx(int idx) {
}

void xf_set_fg_idx(int idx) {
}
