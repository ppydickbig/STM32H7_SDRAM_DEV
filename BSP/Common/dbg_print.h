#ifndef __DBG_PRINT_H
#define __DBG_PRINT_H

#include "main.h"

void dbg_init(void);
void dbg_printf(const char *fmt, ...);

#define DBG_PRINT(fmt, ...)  dbg_printf(fmt, ##__VA_ARGS__)

#endif
