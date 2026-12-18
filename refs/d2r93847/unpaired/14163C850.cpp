typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
#define va_start(ap, x) __va_start(&ap, x)

int sub_000000014163C280(int nValue, void* pTarget, const char* szFormat, va_list* pArgs);   // 0x000000014163C280

// 0x000000014163C850
int sub_000000014163C850(int nValue, void* pTarget, const char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);
    return sub_000000014163C280(nValue, pTarget, szFormat, &args);
}
