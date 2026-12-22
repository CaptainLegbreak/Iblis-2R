#include <stdarg.h>
extern void sub_000000014153D2A0(void*, void*, void*, void*, int, va_list); // 0x000000014153D2A0
extern unsigned int g_0000000141D3ADD8; // 0x0000000141D3ADD8
// 0x000000014153D4C0
void sub_000000014153D4C0(void* a, void* b, void* c, void* d, ...)
{
    if (g_0000000141D3ADD8 >= 2) {
        va_list args;
        va_start(args, d);
        sub_000000014153D2A0(a, b, c, d, 2, args);
        va_end(args);
    }
}
