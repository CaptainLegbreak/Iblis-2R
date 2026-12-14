#pragma pack(push, 4)
struct Entry_140E13630
{
    int n00;                                    // 0x00
    unsigned long long* pTarget;                // 0x04
    long long n0C;                              // 0x0C
    unsigned long long nOffset;                 // 0x14
    int nIndex;                                 // 0x1C
    char aUnk20[0x10];                          // 0x20
};
#pragma pack(pop)

struct Layout_140E13630
{
    unsigned long long nAlignment;              // 0x00
    unsigned long long nOffset;                 // 0x08
    int nEntries;                               // 0x10
    int nPad14;                                 // 0x14
    Entry_140E13630 aEntries[1];                // 0x18

    void AddUInt(int nUnused, unsigned long long* pOut);
};

// Aligns the running offset, records a 4-byte entry at it for pOut, and writes the offset to pOut.
// 0x0000000140E13630
void Layout_140E13630::AddUInt(int nUnused, unsigned long long* pOut)
{
    unsigned long long nAlign = nAlignment;
    unsigned long long nCurrent = nOffset;
    unsigned long long nPad = nAlign - nCurrent % nAlign;
    nOffset = nPad != nAlign ? nCurrent + nPad : nCurrent;
    Entry_140E13630* pEntry = &aEntries[nEntries++];
    Entry_140E13630& tEntry = *pEntry;
    tEntry = Entry_140E13630();
    tEntry.pTarget = pOut;
    tEntry.n0C = 0;
    tEntry.nOffset = nOffset;
    tEntry.nIndex = -1;
    nOffset += 4;
    *pOut = tEntry.nOffset;
}
