typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#define va_start(ap, x) __va_start(&ap, x)

void sub_0000000141206950(const char* szFormat, va_list args);   // 0x0000000141206950

// 0x0000000140078320
void sub_0000000140078320(const char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);
    sub_0000000141206950(szFormat, args);
}
