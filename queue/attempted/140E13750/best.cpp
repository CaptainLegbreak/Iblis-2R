// Reserves a 16-byte header slot for pTarget and then an array of 4-byte elements: the array's entry points back at
// the header (its count lives 4 bytes in, its data pointer 8 bytes in) and takes the element count.
#pragma pack(push, 4)
struct Entry_140E13750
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

struct Layout_140E13750
{
    unsigned long long nAlign;      // 0x00
    unsigned long long nOffset;     // 0x08
    int nEntries;                   // 0x10
    char unk0x14[0x04];
    Entry_140E13750 aEntries[1];    // 0x18
};

struct ArrayDesc_140E13750
{
    char unk0x00[0x14];
    int nCount;                     // 0x14
};

inline unsigned long long AlignUp_140E13750(unsigned long long nValue, unsigned long long nAlign)
{
    const unsigned long long nPad = nAlign - nValue % nAlign;
    return nPad != nAlign ? nPad + nValue : nValue;
}

// 0x0000000140E13750
void sub_0000000140E13750(Layout_140E13750* pThis, ArrayDesc_140E13750* pDesc, unsigned long long* pTarget)
{
    pThis->nOffset = AlignUp_140E13750(pThis->nOffset, pThis->nAlign);
    int nIndex = pThis->nEntries;
    pThis->nEntries = nIndex + 1;
    Entry_140E13750& rHeader = pThis->aEntries[nIndex];
    rHeader = Entry_140E13750();
    rHeader.pTarget = pTarget;
    rHeader.n0C = 0;
    rHeader.nOffset = pThis->nOffset;
    rHeader.nIndex = -1;
    pThis->nOffset += 0x10;
    const unsigned long long nHeader = rHeader.nOffset;
    *pTarget = nHeader;
    const long long nCount = pDesc->nCount;

    pThis->nOffset = AlignUp_140E13750(pThis->nOffset, pThis->nAlign);
    nIndex = pThis->nEntries;
    pThis->nEntries = nIndex + 1;
    Entry_140E13750& rArray = pThis->aEntries[nIndex];
    rArray = Entry_140E13750();
    rArray.n0C = nHeader + 8;
    rArray.pTarget = nullptr;
    rArray.n00 = 0;
    rArray.nOffset = pThis->nOffset;
    rArray.n20 = nHeader + 4;
    rArray.nIndex = nCount;
    pThis->nOffset += (long long)nCount * 4;
}
