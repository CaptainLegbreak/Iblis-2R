typedef char* va_list;
extern "C" void __cdecl __va_start(va_list* pArgs, ...);
#pragma intrinsic(__va_start)

typedef char* sub_0000000140BD2030_Args;
long long sub_0000000140BD2030(char* pBuffer, unsigned long long nCount, const char* pFormat, sub_0000000140BD2030_Args args);   // 0x0000000140BD2030

struct TextBuffer_140BD3D20
{
    char szText[0x400];     // 0x000
    int nLength;            // 0x400
};

// 0x0000000140BD3D20
int sub_0000000140BD3D20(TextBuffer_140BD3D20* pBuffer, const char* szFormat, ...)
{
    va_list pArgs;
    __va_start(&pArgs, szFormat);
    long long nLength = pBuffer->nLength;
    return pBuffer->nLength += sub_0000000140BD2030(pBuffer->szText + nLength, sizeof(pBuffer->szText) - nLength, szFormat, pArgs);
}
