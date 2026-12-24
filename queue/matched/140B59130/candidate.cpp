typedef char* va_list;
extern "C" void __cdecl __va_start(va_list* pArgs, ...);
#pragma intrinsic(__va_start)

typedef char* sub_0000000140B57380_Args;
long long sub_0000000140B57380(char* pBuffer, unsigned long long nCount, const char* pFormat, sub_0000000140B57380_Args args);   // 0x0000000140B57380

struct TextBuffer_140B59130
{
    char szText[0x400];     // 0x000
    int nLength;            // 0x400
};

// 0x0000000140B59130
int sub_0000000140B59130(TextBuffer_140B59130* pBuffer, const char* szFormat, ...)
{
    va_list pArgs;
    __va_start(&pArgs, szFormat);
    long long nLength = pBuffer->nLength;
    return pBuffer->nLength += sub_0000000140B57380(pBuffer->szText + nLength, sizeof(pBuffer->szText) - nLength, szFormat, pArgs);
}
