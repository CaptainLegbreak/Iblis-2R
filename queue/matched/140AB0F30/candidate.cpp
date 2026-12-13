typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
int sub_0000000140AB0CB0(void* pTarget, const char* pszFormat, va_list args);   // 0x0000000140AB0CB0

struct String_140AB0F30
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];
};

// Builds an empty string and formats into it.
// 0x0000000140AB0F30
String_140AB0F30* sub_0000000140AB0F30(String_140AB0F30* pString, const char* pszFormat, ...)
{
    pString->pData = pString->szBuffer;
    pString->nSize = 0;
    pString->nCapacity = 0x800000000000000fULL;
    pString->pData[0] = 0;

    va_list args;
    __va_start(&args, pszFormat);
    sub_0000000140AB0CB0(pString, pszFormat, args);
    return pString;
}
