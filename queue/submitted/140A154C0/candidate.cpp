typedef char* va_list;
#define va_start(ap, x) ((void)(__va_start(&ap, x)))
extern "C" void __cdecl __va_start(va_list*, ...);

void* sub_0000000140A154F0(void* p1, void* p2, void* p3, void* p4, int n5, void* p6, va_list args);   // 0x0000000140A154F0

// 0x0000000140A154C0
void* sub_0000000140A154C0(void* p1, void* p2, void* p3, void* p4, int n5, void* p6, ...)
{
    va_list args;
    va_start(args, p6);
    return sub_0000000140A154F0(p1, p2, p3, p4, n5, p6, args);
}
