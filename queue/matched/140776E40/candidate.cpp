typedef char* va_list;

void* sub_00000001400C5D20();   // 0x00000001400C5D20
extern "C" int __cdecl __stdio_common_vsnprintf_s(unsigned long long nOptions, char* pBuffer, unsigned long long nBufferCount, unsigned long long nMaxCount, const char* pFormat, void* pLocale, va_list args);

// Formats at most nMaxCount characters into the buffer (the runtime's secure form), returning -1 on failure.
// The fifth argument is not used.
// 0x0000000140776E40
int sub_0000000140776E40(char* pBuffer, unsigned long long nBufferCount, unsigned long long nMaxCount, const char* pFormat, void* pUnused, va_list args)
{
    int nResult = __stdio_common_vsnprintf_s(*static_cast<unsigned long long*>(sub_00000001400C5D20()), pBuffer, nBufferCount, nMaxCount, pFormat, nullptr, args);
    return nResult < 0 ? -1 : nResult;
}
