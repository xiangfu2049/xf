#ifndef XF_UTF8_H
#define XF_UTF8_H

typedef struct UTF8Char {
    int len;
    char buf[5];
} UTF8Char;

typedef struct CodePoint {
    int len;
    int codepoint;
} CodePoint;

UTF8Char xf_codepoint_to_utf8(unsigned int codepoint);
CodePoint xf_next_codepoint(const char* buf, int len);

#endif
