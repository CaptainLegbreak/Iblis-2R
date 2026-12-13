// Variadic front end: formats into the buffer with no count limit through sub_00000001407E7F60.
typedef char* va_list_140BECC90;
extern "C" void __cdecl __va_start(va_list_140BECC90*, ...);
#pragma intrinsic(__va_start)

int sub_00000001407E7F60(char* pBuffer, unsigned long long nBufferCount, unsigned long long nMaxCount, const char* pFormat, void* pUnused, va_list_140BECC90 args);   // 0x00000001407E7F60

// 0x0000000140BECC90
int sub_0000000140BECC90(char* pBuffer, unsigned long long nBufferCount, const char* pFormat, ...)
{
    va_list_140BECC90 args;
    void* pUnused;
    __va_start(&args, pFormat);
    return sub_00000001407E7F60(pBuffer, nBufferCount, ~0ull, pFormat, pUnused, args);
}
