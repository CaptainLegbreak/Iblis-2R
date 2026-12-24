#include <stdarg.h>
extern void sub_00000001414AEC60(void*, void*, void*, void*, int, va_list); // 0x00000001414AEC60
// 0x00000001414AEC30
void sub_00000001414AEC30(void* a, void* b, void* c, void* d, ...)
{
    va_list args;
    va_start(args, d);
    sub_00000001414AEC60(a, b, c, d, 1, args);
    va_end(args);
}
