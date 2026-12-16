extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct String_140035890;
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nRequired);   // 0x000000014005CEC0

// A string with a 0x9A-character buffer of its own; the capacity's top bit marks that buffer.
struct String_1402A5050
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bInline : 1;
    char aBuffer[0x9B];                         // 0x18
};

// Moves a string in: takes over a heap buffer, or copies text held in the source's own buffer.
// 0x00000001402A5050
String_1402A5050* sub_00000001402A5050(String_1402A5050* pThis, String_1402A5050* pOther)
{
    pThis->nSize = 0;
    pThis->pData = pThis->aBuffer;
    pThis->nCapacity = 0xF;
    pThis->bInline = 1;
    pThis->pData[0] = 0;
    char* pText = pOther->pData;
    if (!pOther->bInline)
    {
        pThis->pData = pText;
        pThis->bInline = 0;
        pThis->nSize = pOther->nSize;
        pThis->nCapacity = pOther->nCapacity;
        pOther->nCapacity = 0x9A;
        pOther->bInline = 1;
        return pThis;
    }

    unsigned long long nLength = pOther->nSize;
    pThis->nCapacity = 0x9A;
    sub_000000014005CEC0((String_140035890*)pThis, nLength);
    if (nLength)
        memcpy(pThis->pData, pText, nLength);
    pThis->pData[nLength] = 0;
    pThis->nSize = nLength;
    return pThis;
}
