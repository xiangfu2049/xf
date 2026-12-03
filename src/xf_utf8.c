#include "xf_utf8.h"

UTF8Char xf_codepoint_to_utf8(unsigned int codepoint) {
    UTF8Char result = {};
    if (codepoint <= 0x7F) {
        result.len = 1;
        result.buf[0] = (char)codepoint;
    } else if (codepoint <= 0x7FF) {
        result.len = 2;
    } else if (codepoint <= 0xFFFF) {
        if (0xD800 <= codepoint && codepoint <= 0xDFFF) {
            return result;
        }
        result.len = 3;
    } else if (codepoint <= 0x10FFFF) {
        result.len = 4;
    }
    return result;
}
