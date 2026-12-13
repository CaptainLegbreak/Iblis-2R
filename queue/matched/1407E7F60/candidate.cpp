typedef char* va_list;

void* sub_000000014005F3D0();   // 0x000000014005F3D0
extern "C" int __cdecl __stdio_common_vsnprintf_s(unsigned long long nOptions, char* pBuffer, unsigned long long nBufferCount, unsigned long long nMaxCount, const char* pFormat, void* pLocale, va_list args);

// Formats at most nMaxCount characters into the buffer (the runtime's secure form), returning -1 on failure.
// The fifth argument is not used.
// 0x00000001407E7F60
int sub_00000001407E7F60(char* pBuffer, unsigned long long nBufferCount, unsigned long long nMaxCount, const char* pFormat, void* pUnused, va_list args)
{
    int nResult = __stdio_common_vsnprintf_s(*static_cast<unsigned long long*>(sub_000000014005F3D0()), pBuffer, nBufferCount, nMaxCount, pFormat, nullptr, args);
    return nResult < 0 ? -1 : nResult;
}
