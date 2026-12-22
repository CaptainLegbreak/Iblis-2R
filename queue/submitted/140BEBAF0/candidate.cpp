typedef char* va_list;
extern "C" void __cdecl __va_start(va_list* pArgs, ...);
#pragma intrinsic(__va_start)

int sub_00000001407E7F60(char* pBuffer, unsigned long long nBufferCount, unsigned long long nMaxCount, const char* pFormat, void* pUnused, va_list args);   // 0x00000001407E7F60

// Formats at most nMaxCount characters into a 80-character buffer.
// 0x0000000140BEBAF0
int sub_0000000140BEBAF0(char (&aBuffer)[0x50], unsigned long long nMaxCount, const char* pFormat, ...)
{
    va_list args;
    __va_start(&args, pFormat);
    return sub_00000001407E7F60(aBuffer, sizeof(aBuffer), nMaxCount, pFormat, nullptr, args);
}
