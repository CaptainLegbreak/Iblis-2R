// Reserves a 20-byte slot: aligns the running offset up to the alignment, records a new entry for the slot (its
// owner pointer, its offset, no index), advances the offset and writes the slot's offset to the owner.
#pragma pack(push, 4)
struct Entry_140E13C40
{
    int n00;                        // 0x00
    unsigned long long* pTarget;    // 0x04
    unsigned long long n0C;         // 0x0C
    unsigned long long nOffset;     // 0x14
    int nIndex;                     // 0x1C
    char unk0x20[0x30 - 0x20];
};
#pragma pack(pop)

struct Layout_140E13C40
{
    unsigned long long nAlign;      // 0x00
    unsigned long long nOffset;     // 0x08
    int nEntries;                   // 0x10
    char unk0x14[0x04];
    Entry_140E13C40 aEntries[1];    // 0x18
};

inline unsigned long long AlignUp_140E13C40(unsigned long long nValue, unsigned long long nAlign)
{
    const unsigned long long nPad = nAlign - nValue % nAlign;
    return nPad != nAlign ? nPad + nValue : nValue;
}

// 0x0000000140E13C40
void sub_0000000140E13C40(Layout_140E13C40* pThis, void* pUnused, unsigned long long* pTarget)
{
    pThis->nOffset = AlignUp_140E13C40(pThis->nOffset, pThis->nAlign);
    const int nIndex = pThis->nEntries;
    pThis->nEntries = nIndex + 1;
    Entry_140E13C40& rEntry = pThis->aEntries[nIndex];
    rEntry = Entry_140E13C40();
    rEntry.pTarget = pTarget;
    rEntry.n0C = 0;
    rEntry.nOffset = pThis->nOffset;
    rEntry.nIndex = -1;
    pThis->nOffset += 0x14;
    *pTarget = rEntry.nOffset;
}
