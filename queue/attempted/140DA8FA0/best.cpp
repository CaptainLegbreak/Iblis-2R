typedef char* va_list;
#define va_start(ap, x) ((void)(__va_start(&ap, x)))
extern "C" void __cdecl __va_start(va_list*, ...);

void sub_0000000140DA8A30(int n1, void* p2, const char* szFormat, va_list* pArgs);   // 0x0000000140DA8A30

// 0x0000000140DA8FA0
void sub_0000000140DA8FA0(int n1, void* p2, const char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);
    sub_0000000140DA8A30(n1, p2, szFormat, &args);
}
