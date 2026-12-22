#pragma pack(push, 4)
struct Entry_140E1DA10
{
    int n00;                                    // 0x00
    unsigned long long* pTarget;                // 0x04
    unsigned long long n0C;                     // 0x0C
    unsigned long long nOffset;                 // 0x14
    int nIndex;                                 // 0x1C
    unsigned long long nCountAt;                // 0x20
    char aUnk28[0x08];                          // 0x28
};
#pragma pack(pop)

struct Layout_140E1DA10
{
    unsigned long long nAlign;      // 0x00
    unsigned long long nOffset;     // 0x08
    int nEntries;                   // 0x10
    char unk0x14[0x04];
    Entry_140E1DA10 aEntries[1];    // 0x18
};

struct Desc_140E1DA10
{
    char unk0x00[0x18];
    int nCount;                     // 0x18
};

inline unsigned long long AlignUp_140E1DA10(unsigned long long nValue, unsigned long long nAlign)
{
    const unsigned long long nPad = nAlign - nValue % nAlign;
    return nPad != nAlign ? nPad + nValue : nValue;
}

static __forceinline void AddBlock_140E1DA10(Layout_140E1DA10* pThis, unsigned long long* pTarget)
{
    pThis->nOffset = AlignUp_140E1DA10(pThis->nOffset, pThis->nAlign);
    const int nIndex = pThis->nEntries;
    pThis->nEntries = nIndex + 1;
    Entry_140E1DA10& rEntry = pThis->aEntries[nIndex];
    rEntry = Entry_140E1DA10();
    rEntry.pTarget = pTarget;
    rEntry.n0C = 0;
    rEntry.nOffset = pThis->nOffset;
    rEntry.nIndex = -1;
    pThis->nOffset += 0x28;
    *pTarget = rEntry.nOffset;
}

static __forceinline void AddArray_140E1DA10(Layout_140E1DA10* pThis, int nCount, unsigned long long nCountAt, unsigned long long nDataAt)
{
    pThis->nOffset = AlignUp_140E1DA10(pThis->nOffset, pThis->nAlign);
    const int nIndex = pThis->nEntries;
    pThis->nEntries = nIndex + 1;
    Entry_140E1DA10& rArray = pThis->aEntries[nIndex];
    rArray = Entry_140E1DA10();
    rArray.n0C = nDataAt;
    rArray.pTarget = 0;
    rArray.n00 = 0;
    rArray.nOffset = pThis->nOffset;
    rArray.nIndex = nCount;
    rArray.nCountAt = nCountAt;
    pThis->nOffset += nCount;
}

// Records a 0x28-byte header block for pTarget (its offset written to pTarget), then a dependent array of
// twice the descriptor's count, whose count and data fields live at +0x1C and +0x20 of that header.
// 0x0000000140E1DA10
void sub_0000000140E1DA10(Layout_140E1DA10* pThis, Desc_140E1DA10* pDesc, unsigned long long* pTarget)
{
    AddBlock_140E1DA10(pThis, pTarget);
    AddArray_140E1DA10(pThis, pDesc->nCount * 2, *pTarget + 0x1C, *pTarget + 0x20);
}
