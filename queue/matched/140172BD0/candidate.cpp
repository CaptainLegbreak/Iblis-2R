extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

// String with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};

// Move constructor: takes over owned storage (leaving the source marked as not owning it), else copies the text.
// 0x0000000140172BD0
String_1400357E0* sub_0000000140172BD0(String_1400357E0* pTo, String_1400357E0* pFrom)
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
    pTo->reserve(nSize);
    if (nSize)
        memcpy(pTo->pData, pData, nSize);
    pTo->pData[nSize] = '\0';
    pTo->nSize = nSize;
    return pTo;
}
