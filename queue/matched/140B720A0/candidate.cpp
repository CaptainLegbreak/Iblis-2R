// Variadic front end: formats into the buffer with no count limit through sub_0000000140776E40.
typedef char* va_list_140B720A0;
extern "C" void __cdecl __va_start(va_list_140B720A0*, ...);
#pragma intrinsic(__va_start)

int sub_0000000140776E40(char* pBuffer, unsigned long long nBufferCount, unsigned long long nMaxCount, const char* pFormat, void* pUnused, va_list_140B720A0 args);   // 0x0000000140776E40

// 0x0000000140B720A0
int sub_0000000140B720A0(char* pBuffer, unsigned long long nBufferCount, const char* pFormat, ...)
{
    va_list_140B720A0 args;
    __va_start(&args, pFormat);
    return sub_0000000140776E40(pBuffer, nBufferCount, ~0ull, pFormat, nullptr, args);
}
