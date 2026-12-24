// Variadic front end: formats into pThis through sub_00000001400851D0 and returns pThis.
typedef char* va_list_140084AD0;
extern "C" void __cdecl __va_start(va_list_140084AD0*, ...);
#pragma intrinsic(__va_start)

void sub_00000001400851D0(void* pThis, const char* szFormat, va_list_140084AD0 args);   // 0x00000001400851D0

// 0x0000000140084AD0
void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...)
{
    va_list_140084AD0 args;
    __va_start(&args, szFormat);
    sub_00000001400851D0(pThis, szFormat, args);
    return pThis;
}
