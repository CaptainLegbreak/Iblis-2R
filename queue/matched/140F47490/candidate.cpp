typedef char* va_list;
extern "C" void __cdecl __va_start(va_list* pArgs, ...);
#pragma intrinsic(__va_start)

int sub_00000001407E7F60(char* pBuffer, unsigned long long nBufferSize, unsigned long long nMaxCount, const char* szFormat, void* pUnused, va_list pArgs);   // 0x00000001407E7F60

struct ShortText_140F47490
{
    char szText[9];         // 0x00
};

// 0x0000000140F47490
unsigned int sub_0000000140F47490(ShortText_140F47490* pText, const char* szFormat, ...)
{
    va_list pArgs;
    __va_start(&pArgs, szFormat);
    unsigned int nWritten = sub_00000001407E7F60(pText->szText, sizeof(pText->szText), (unsigned long long)-1, szFormat, nullptr, pArgs);
    pText->szText[8] = 0;
    return nWritten > 8 ? 8 : nWritten;
}
