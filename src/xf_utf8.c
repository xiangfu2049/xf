#include "xf_utf8.h"

/*
  UTF-8 (8-bit Unicode Transformation Format)
  Code point <-> UTF-8
  U+0000 - U+007F:     0xxxxxxx
  U+0080 - U+07FF:     110xxxxx 10xxxxxx
  U+0800 - U+FFFF:     1110xxxx 10xxxxxx 10xxxxxx
  U+010000 - U+10FFFF: 11110xxx 10xxxxxx 10xxxxxx 10xxxxxx
*/

XFUTF8Char xf_codepoint_to_utf8(uint32_t codepoint) {
    XFUTF8Char result = {};
    if (codepoint <= 0x7F) {
        result.len = 1;
        result.buf[0] = (char)codepoint;
    } else if (codepoint <= 0x7FF) {
        result.len = 2;
        result.buf[0] = codepoint >> 6 & 0b00011111 | 0b11000000;
        result.buf[1] = codepoint & 0b00111111 | 0b10000000;
    } else if (codepoint <= 0xFFFF) {
        if (0xD800 <= codepoint && codepoint <= 0xDFFF) {
            return result;
        }
        result.len = 3;
        result.buf[0] = codepoint >> 12 & 0b00001111 | 0b11100000;
        result.buf[1] = codepoint >> 6 & 0b00111111 | 0b10000000;
        result.buf[2] = codepoint & 0b00111111 | 0b10000000;
    } else if (codepoint <= 0x10FFFF) {
        result.len = 4;
        result.buf[0] = codepoint >> 18 & 0b00000111 | 0b11110000;
        result.buf[1] = codepoint >> 12 & 0b00111111 | 0b10000000;
        result.buf[2] = codepoint >> 6 & 0b00111111 | 0b10000000;
        result.buf[3] = codepoint & 0b00111111 | 0b10000000;
    }
    return result;
}

XFCodePoint xf_utf8_to_codepoint(const char* buf, size_t len) {
    XFCodePoint result = {};
    if (len < 1) {
        return result;
    }
    char byte1 = buf[0];
    if ((byte1 & 0b10000000) == 0) {
        result.len = 1;
        result.codepoint = byte1;
    } else if ((byte1 & 0b11100000) == 0b11000000) {
        int count = 2;
        if (len < count) {
            return result;
        }
        int codepoint = (byte1 & 0b00011111) << 6;
        for (int i = 1; i < count; i++) {
            if ((buf[i] & 0b11000000) != 0b10000000) {
                return result;
            }
            codepoint |= ((buf[i] & 0b00111111) << 6 * (count - 1 - i));
        }
        if (codepoint < 0x80 || codepoint > 0x7FF) {
            return result;
        }
        result.len = count;
        result.codepoint = codepoint;
    } else if ((byte1 & 0b11110000) == 0b11100000) {
        int count = 3;
        if (len < count) {
            return result;
        }
        int codepoint = (byte1 & 0b00001111) << 12;
        for (int i = 1; i < count; i++) {
            if ((buf[i] & 0b11000000) != 0b10000000) {
                return result;
            }
            codepoint |= ((buf[i] & 0b00111111) << 6 * (count - 1 - i));
        }
        if (codepoint < 0x800 || codepoint > 0xFFFF) {
            return result;
        }
        if (0xD800 <= codepoint && codepoint <= 0xDFFF) {
            return result;
        }
        result.len = count;
        result.codepoint = codepoint;
    } else if ((byte1 & 0b11111000) == 0b11110000) {
        int count = 4;
        if (len < count) {
            return result;
        }
        int codepoint = (byte1 & 0b00000111) << 18;
        for (int i = 1; i < count; i++) {
            if ((buf[i] & 0b11000000) != 0b10000000) {
                return result;
            }
            codepoint |= ((buf[i] & 0b00111111) << 6 * (count - 1 - i));
        }
        if (codepoint < 0x10000 || codepoint > 0x10FFFF) {
            return result;
        }
        result.len = count;
        result.codepoint = codepoint;
    }
    return result;
}

size_t xf_utf8_to_codepoint_count(const char* buf, size_t len) {
    size_t result = 0;
    return result;
}

bool xf_is_utf8_bom(const char* buf, size_t len) {
    bool result = false;
    if (len == 3) {
        unsigned char a = buf[0];
        unsigned char b = buf[1];
        unsigned char c = buf[2];
        if (a == 0b11101111 && b == 0b10111011 && c == 0b10111111) {
            result = true;
        }
    }
    return result;
}
