// Reserves a 28-byte header slot for pTarget, then two more packed entries; each entry points at a part of the
// header and takes the counts from the descriptor.
#pragma pack(push, 4)
struct Entry_0000000140E14F20
{
    int n00;                        // 0x00
    unsigned long long* pTarget;    // 0x04
    unsigned long long n0C;         // 0x0C
    unsigned long long nOffset;     // 0x14
    int nIndex;                     // 0x1C
    unsigned long long n20;         // 0x20
    unsigned long long n28;         // 0x28
};
#pragma pack(pop)

struct Layout_0000000140E14F20
{
    unsigned long long nAlign;      // 0x00
    unsigned long long nOffset;     // 0x08
    int nEntries;                   // 0x10
    char unk0x14[0x04];
    Entry_0000000140E14F20 aEntries[1];   // 0x18
};

struct ArrayDesc_0000000140E14F20
{
    char unk0x00[0x14];
    int nCount;                     // 0x14
    int nStride;                    // 0x18
};

inline unsigned long long AlignUp_0000000140E14F20(unsigned long long nValue, unsigned long long nAlign)
{
    const unsigned long long nPad = nAlign - nValue % nAlign;
    return nPad != nAlign ? nPad + nValue : nValue;
}

// 0x0000000140E14F20
void sub_0000000140E14F20(Layout_0000000140E14F20* pThis, ArrayDesc_0000000140E14F20* pDesc, unsigned long long* pTarget)
{
    pThis->nOffset = AlignUp_0000000140E14F20(pThis->nOffset, pThis->nAlign);
    int nIndex = pThis->nEntries;
    pThis->nEntries = nIndex + 1;
    Entry_0000000140E14F20& rHeader = pThis->aEntries[nIndex];
    rHeader = Entry_0000000140E14F20();
    rHeader.pTarget = pTarget;
    rHeader.n0C = 0;
    rHeader.nOffset = pThis->nOffset;
    rHeader.nIndex = -1;
    pThis->nOffset += 0x1C;
    *pTarget = rHeader.nOffset;
    const unsigned long long nHeader = *pTarget;
    const int nBytes = pDesc->nCount * 2;

    pThis->nOffset = AlignUp_0000000140E14F20(pThis->nOffset, pThis->nAlign);
    nIndex = pThis->nEntries;
    pThis->nEntries = nIndex + 1;
    Entry_0000000140E14F20& rArray = pThis->aEntries[nIndex];
    rArray = Entry_0000000140E14F20();
    rArray.n0C = nHeader + 8;
    rArray.pTarget = nullptr;
    rArray.n00 = 0;
    rArray.nOffset = pThis->nOffset;
    rArray.nIndex = nBytes;
    rArray.n20 = nHeader + 4;
    pThis->nOffset += (long long)nBytes * 4;

    const int nTail = (pDesc->nCount + 1) * pDesc->nStride;
    const unsigned long long nBase = *pTarget;
    pThis->nOffset = AlignUp_0000000140E14F20(pThis->nOffset, pThis->nAlign);
    nIndex = pThis->nEntries;
    pThis->nEntries = nIndex + 1;
    Entry_0000000140E14F20& rThird = pThis->aEntries[nIndex];
    rThird = Entry_0000000140E14F20();
    rThird.n0C = nBase + 0x14;
    rThird.pTarget = nullptr;
    rThird.n00 = 0;
    rThird.nOffset = pThis->nOffset;
    rThird.n20 = nBase + 0x10;
    rThird.nIndex = nTail;
    pThis->nOffset += (long long)nTail * 2;
}
