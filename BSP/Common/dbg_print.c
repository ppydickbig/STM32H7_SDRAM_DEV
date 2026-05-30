#include "dbg_print.h"
#include "stdio.h"
#include "stdarg.h"

#define DBG_PRINT_BUFFER_SIZE 256U

static volatile uint32_t dbg_lock;

static uint32_t dbg_in_isr(void)
{
    return (__get_IPSR() != 0U);
}

static void dbg_lock_acquire(void)
{
    if (dbg_in_isr()) {
        return;
    }

    while (__LDREXW((volatile uint32_t *)&dbg_lock) != 0U ||
           __STREXW(1U, (volatile uint32_t *)&dbg_lock) != 0U) {
        __CLREX();
    }
    __DMB();
}

static void dbg_lock_release(void)
{
    if (dbg_in_isr()) {
        return;
    }

    __DMB();
    dbg_lock = 0U;
}

void dbg_init(void)
{
    dbg_lock = 0U;
}

void dbg_printf(const char *fmt, ...)
{
    va_list args;
    char buf[DBG_PRINT_BUFFER_SIZE];
    uint32_t tick = HAL_GetTick();
    int prefix_len;
    int body_len;

    dbg_lock_acquire();

    prefix_len = snprintf(buf, sizeof(buf), "[%lu.%03lu] ", tick / 1000U, tick % 1000U);
    if (prefix_len < 0) {
        dbg_lock_release();
        return;
    }
    if ((uint32_t)prefix_len >= sizeof(buf)) {
        prefix_len = (int)sizeof(buf) - 1;
    }

    va_start(args, fmt);
    body_len = vsnprintf(&buf[prefix_len], sizeof(buf) - (uint32_t)prefix_len, fmt, args);
    va_end(args);

    if (body_len < 0) {
        dbg_lock_release();
        return;
    }

    fputs(buf, stdout);
    dbg_lock_release();
}
