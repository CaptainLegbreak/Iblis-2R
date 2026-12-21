struct Source_140EDD8F0
{
    char pad00[0x34];
    unsigned char nFlags;                   // 0x34
    char pad35[0x23];
    int nIndex;                             // 0x58
    int nValue;                             // 0x5C
};

struct Strided_140EDD8F0
{
    char* pBase;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

struct Key_140EDD8F0
{
    float f;
};

struct Entry_140EDD8F0
{
    Key_140EDD8F0 tKey;                     // 0x00
    int nValue;                             // 0x04
    void* pUnused;                          // 0x08
};

struct Output_140EDD8F0
{
    Entry_140EDD8F0* pEntries;              // 0x00
};

// Fills one 16-byte entry per strided source: a key of (index + 1) with bit 3 when both flag bits 3 and 4 are set
// and bit 4 when flag bit 6 is set, the source's value, and a null pointer.
// 0x0000000140EDD8F0
void sub_0000000140EDD8F0(Output_140EDD8F0* pOut, const Strided_140EDD8F0* pIn)
{
    char* pBase = pIn->pBase;
    unsigned int nStride = pIn->nStride;
    Entry_140EDD8F0* pEntries = pOut->pEntries;
    for (unsigned int i = 0; i < pIn->nCount; ++i)
    {
        Source_140EDD8F0* pSource = *(Source_140EDD8F0**)(pBase + nStride * i);
        unsigned char nFlags = pSource->nFlags;
        float fKey;
        unsigned int* pBits = (unsigned int*)&fKey;
        *pBits = pSource->nIndex + 1;
        if ((nFlags & 0x18) == 0x18)
            *pBits |= 8;
        if (nFlags & 0x40)
            *pBits |= 0x10;
        Entry_140EDD8F0* pEntry = &pEntries[i];
        pEntry->tKey.f = fKey;
        pEntry->nValue = pSource->nValue;
        pEntry->pUnused = 0;
    }
}
