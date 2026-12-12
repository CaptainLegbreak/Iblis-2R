// Variadic front end: formats into pThis through sub_000000014005EF90 and returns pThis.
typedef char* va_list_14005EDE0;
extern "C" void __cdecl __va_start(va_list_14005EDE0*, ...);
#pragma intrinsic(__va_start)

void sub_000000014005EF90(void* pThis, const char* szFormat, va_list_14005EDE0 args);   // 0x000000014005EF90

// 0x000000014005EDE0
void* sub_000000014005EDE0(void* pThis, const char* szFormat, ...)
{
    va_list_14005EDE0 args;
    __va_start(&args, szFormat);
    sub_000000014005EF90(pThis, szFormat, args);
    return pThis;
}
