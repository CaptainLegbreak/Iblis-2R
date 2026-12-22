// Reserves a 24-byte header and the 16-bit array that follows it: two layout entries, the header's (its owner
// pointer, no index) and the array's (patching the header's data pointer at +0x10 and count at +0x0C).
#pragma pack(push, 4)
struct Entry_140E19E00
{
    int n00;                                // 0x00
    unsigned long long* pTarget;            // 0x04
    void* p0C;                              // 0x0C  the pointer to patch with the array's place
    unsigned long long nOffset;             // 0x14
    int nIndex;                             // 0x1C  -1, or the array's element count
    void* p20;                              // 0x20  the count to patch
    char unk0x28[0x30 - 0x28];
};
#pragma pack(pop)

struct Layout_140E19E00
{
    unsigned long long nAlign;              // 0x00
    unsigned long long nOffset;             // 0x08
    int nEntries;                           // 0x10
    char unk0x14[0x04];
    Entry_140E19E00 aEntries[1];            // 0x18
};

struct Source_140E19E00
{
    char unk0x00[0x18];
    int nCount;                             // 0x18
};

// The reserved header: the array's count and place are patched in at load.
struct Header_140E19E00
{
    char unk0x00[0x0C];
    int nCount;                             // 0x0C
    unsigned short* pData;                  // 0x10
};

inline unsigned long long AlignUp_140E19E00(unsigned long long nValue, unsigned long long nAlign)
{
    const unsigned long long nPad = nAlign - nValue % nAlign;
    return nPad != nAlign ? nPad + nValue : nValue;
}

// 0x0000000140E19E00
void sub_0000000140E19E00(Layout_140E19E00* pThis, const Source_140E19E00* pSource, unsigned long long* pTarget)
{
    pThis->nOffset = AlignUp_140E19E00(pThis->nOffset, pThis->nAlign);
    int nIndex = pThis->nEntries;
    pThis->nEntries = nIndex + 1;
    Entry_140E19E00& rEntry = pThis->aEntries[nIndex];
    rEntry = Entry_140E19E00();
    rEntry.pTarget = pTarget;
    rEntry.p0C = nullptr;
    rEntry.nOffset = pThis->nOffset;
    rEntry.nIndex = -1;
    pThis->nOffset += 0x18;
    *pTarget = rEntry.nOffset;
    Header_140E19E00* pHeader = reinterpret_cast<Header_140E19E00*>(*pTarget);

    int nElements = pSource->nCount * 2;
    pThis->nOffset = AlignUp_140E19E00(pThis->nOffset, pThis->nAlign);
    nIndex = pThis->nEntries;
    pThis->nEntries = nIndex + 1;
    Entry_140E19E00& rArray = pThis->aEntries[nIndex];
    rArray = Entry_140E19E00();
    rArray.p0C = &pHeader->pData;
    rArray.pTarget = nullptr;
    rArray.n00 = 0;
    rArray.nOffset = pThis->nOffset;
    rArray.p20 = &pHeader->nCount;
    rArray.nIndex = nElements;
    pThis->nOffset += nElements * 2ull;
}
