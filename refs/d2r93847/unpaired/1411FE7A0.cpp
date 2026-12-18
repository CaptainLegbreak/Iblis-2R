// Variadic forwarder to 0x1411FDF20 with the va_list.

typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#define va_start(ap, x) __va_start(&ap, x)

void* sub_00000001411FDF20(void* pArg, const char* szFormat, va_list args);   // 0x00000001411FDF20

// 0x00000001411FE7A0
void* sub_00000001411FE7A0(void* pArg, const char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);
    return sub_00000001411FDF20(pArg, szFormat, args);
}
