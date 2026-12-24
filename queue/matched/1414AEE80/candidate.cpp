#include <stdarg.h>
extern void sub_00000001414AEC60(void*, void*, void*, void*, int, va_list); // 0x00000001414AEC60
extern unsigned int g_0000000141C4BBD8; // 0x0000000141C4BBD8
// 0x00000001414AEE80
void sub_00000001414AEE80(void* a, void* b, void* c, void* d, ...)
{
    if (g_0000000141C4BBD8 >= 2) {
        va_list args;
        va_start(args, d);
        sub_00000001414AEC60(a, b, c, d, 2, args);
        va_end(args);
    }
}
