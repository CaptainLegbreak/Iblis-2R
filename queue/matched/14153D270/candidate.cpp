#include <stdarg.h>
extern void sub_000000014153D2A0(void*, void*, void*, void*, int, va_list); // 0x000000014153D2A0
// 0x000000014153D270
void sub_000000014153D270(void* a, void* b, void* c, void* d, ...)
{
    va_list args;
    va_start(args, d);
    sub_000000014153D2A0(a, b, c, d, 1, args);
    va_end(args);
}
