typedef char* va_list;
#define va_start(ap, x) ((void)(__va_start(&ap, x)))
extern "C" void __cdecl __va_start(va_list*, ...);

void* sub_00000001409A28E0(void* p1, void* p2, void* p3, void* p4, int n5, void* p6, va_list args);   // 0x00000001409A28E0

// 0x00000001409A28B0
void* sub_00000001409A28B0(void* p1, void* p2, void* p3, void* p4, int n5, void* p6, ...)
{
    va_list args;
    va_start(args, p6);
    return sub_00000001409A28E0(p1, p2, p3, p4, n5, p6, args);
}
