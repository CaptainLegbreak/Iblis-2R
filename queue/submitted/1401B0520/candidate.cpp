extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

// String with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nCapacity);   // 0x000000014005CEC0

// Move constructor: takes over owned storage (leaving the source marked as not owning it), else copies the text.
// 0x00000001401B0520
String_140035890* sub_00000001401B0520(String_140035890* pTo, String_140035890* pFrom)
{
    pTo->nSize = 0;
    pTo->pData = pTo->aBuffer;
    pTo->nCapacity = 0xF;
    pTo->bNotOwned = 1;
    pTo->aBuffer[0] = '\0';
    char* pData = pFrom->pData;
    if (!pFrom->bNotOwned)
    {
        pTo->pData = pData;
        pTo->bNotOwned = 0;
        pTo->nSize = pFrom->nSize;
        pTo->nCapacity = pFrom->nCapacity;
        pFrom->nCapacity = 0x2F;
        pFrom->bNotOwned = 1;
        return pTo;
    }
    const unsigned long long nSize = pFrom->nSize;
    pTo->nCapacity = 0x2F;
    pTo->bNotOwned = 1;
    sub_000000014005CEC0(pTo, nSize);
    if (nSize)
        memcpy(pTo->pData, pData, nSize);
    pTo->pData[nSize] = '\0';
    pTo->nSize = nSize;
    return pTo;
}
