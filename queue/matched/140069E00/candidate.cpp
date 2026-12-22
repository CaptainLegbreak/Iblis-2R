extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" void* memmove(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0
// iblis: differs the linker folds memcpy and memmove into one body; this branch copies text that may overlap

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

void sub_000000014005CEC0(String_140035890* pString, unsigned long long nCapacity);   // 0x000000014005CEC0

// non-original: the parameter as a one-member struct passed by value, which gives the original's register order
struct Param2_140069E00 { unsigned long long value; };
// Replaces the string's text with nCount characters from pText, which may point into the string itself.
// 0x0000000140069E00
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount_p)
{
    unsigned long long nCount = nCount_p.value;
    String_140035890* pThis = pString;
    unsigned long long nOffset = pText - pThis->pData;
    sub_000000014005CEC0(pThis, nCount);
    char* pData = pThis->pData;
    if (nCount)
    {
        if (nOffset < pThis->nSize)
            memmove(pData, pData + nOffset, nCount);
        else
            memcpy(pData, pText, nCount);
    }
    pThis->pData[nCount] = '\0';
    pThis->nSize = nCount;
    return pThis;
}
