// Variadic forwarder to 0x141B450C0 with the va_list.

typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#define va_start(ap, x) __va_start(&ap, x)

void* sub_0000000141B450C0(void* pArg, const char* szFormat, va_list args);   // 0x0000000141B450C0

// 0x0000000141B45090
void* sub_0000000141B45090(void* pArg, const char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);
    return sub_0000000141B450C0(pArg, szFormat, args);
}
