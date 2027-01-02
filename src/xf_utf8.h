#ifndef XF_UTF8_H
#define XF_UTF8_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct XFUTF8Char {
    size_t len;
    char buf[8];
} XFUTF8Char;

typedef struct XFCodePoint {
    size_t len;
    uint32_t codepoint;
} XFCodePoint;

XFUTF8Char xf_codepoint_to_utf8(uint32_t codepoint);
XFCodePoint xf_utf8_to_codepoint(const char* buf, size_t len);
size_t xf_utf8_to_codepoint_count(const char* buf, size_t len);
bool xf_is_utf8_bom(const char* buf, size_t len);

#endif
