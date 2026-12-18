#ifndef XF_PRINT_H
#define XF_PRINT_H

#include <stdbool.h>
#include <stddef.h>

void xf_print_buf(const char* buf, size_t len);
void xf_reset_style();
void xf_set_bg_idx(int idx);
void xf_set_fg_idx(int idx);

#endif
