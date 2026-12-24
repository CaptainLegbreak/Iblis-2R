typedef char* va_list;
#define va_start(ap, x) ((void)(__va_start(&ap, x)))
extern "C" void __cdecl __va_start(va_list*, ...);

int sub_0000000140776E40(char* pBuffer, unsigned long long nBufferCount, unsigned long long nMaxCount, const char* szFormat, void* pUnused, va_list args);   // 0x0000000140776E40

// Formats at most nMaxCount characters into the buffer.
// 0x0000000140B6FAE0
int sub_0000000140B6FAE0(char* pBuffer, unsigned long long nBufferCount, unsigned long long nMaxCount, const char* szFormat, ...)
{
    va_list args;
    va_start(args, szFormat);
    return sub_0000000140776E40(pBuffer, nBufferCount, nMaxCount, szFormat, nullptr, args);
}
