extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" unsigned long long __cdecl strlen(const char* szText);
#pragma intrinsic(strlen)

struct String_140085BF0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aInline[0x3D];                         // 0x18
};

void sub_000000014005CEC0(String_140085BF0* pString, unsigned long long nRequired);   // 0x000000014005CEC0
// iblis: differs the string here has a 0x3C-character inline buffer

// Constructs a string with a 0x3C-character inline buffer from a C string.
// 0x0000000140085BF0
String_140085BF0* sub_0000000140085BF0(String_140085BF0* pString, const char* szText)
{
    pString->nSize = 0;
    pString->pData = pString->aInline;
    pString->nCapacity = 0xF;
    pString->bNotOwned = 1;
    pString->aInline[0] = 0;
    unsigned long long nLength = 0;
    if (*szText)
    {
        nLength = strlen(szText);
        pString->nCapacity = 0x3C;
        pString->bNotOwned = 1;
        sub_000000014005CEC0(pString, nLength);
        if (nLength)
            memcpy(pString->pData, szText, nLength);
    }
    else
    {
        pString->nCapacity = 0x3C;
        pString->bNotOwned = 1;
        sub_000000014005CEC0(pString, 0);
    }
    pString->pData[nLength] = 0;
    pString->nSize = nLength;
    return pString;
}
