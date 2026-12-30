struct Offsets_140E94C90
{
    unsigned int a[12];
};
struct Source_140E94C90
{
    unsigned int n0;
    unsigned int nValue;            // 0x04
};
// The first argument of 0x140E947F0 and 0x140E94D70 is one that neither reads and nobody sets; its value is not known.
// The offsets that one particle's indices are made from.
struct Table_140E941A0
{
    Offsets_140E94C90* pOffsets;            // 0x00
    unsigned int nPerItem;                  // 0x08
};
void sub_0000000140E94370(Offsets_140E94C90** ppOffsets, const Source_140E94C90* pSource, unsigned int* pOut, unsigned int nCount);   // 0x0000000140E94370
void sub_0000000140E94540(Offsets_140E94C90** ppOffsets, const Source_140E94C90* pSource, unsigned int* pOut, unsigned int nCount);   // 0x0000000140E94540
void sub_0000000140E94630(Offsets_140E94C90** ppOffsets, const Source_140E94C90* pSource, unsigned int* pOut, unsigned int nCount);   // 0x0000000140E94630
void sub_0000000140E947F0(Offsets_140E94C90** ppOffsets, const Source_140E94C90* pSource, unsigned int* pOut, unsigned int nCount);   // 0x0000000140E947F0
void sub_0000000140E94450(Offsets_140E94C90** ppOffsets, const Source_140E94C90* pSource, unsigned int* pOut, unsigned int nCount);   // 0x0000000140E94450
void sub_0000000140E94860(Offsets_140E94C90** ppOffsets, const Source_140E94C90* pSource, unsigned int* pOut, unsigned int nCount);   // 0x0000000140E94860
void sub_0000000140E94900(Offsets_140E94C90** ppOffsets, const Source_140E94C90* pSource, unsigned short* pOut, unsigned int nCount);   // 0x0000000140E94900
void sub_0000000140E94C90(Offsets_140E94C90** ppOffsets, const Source_140E94C90* pSource, unsigned short* pOut, unsigned int nCount);   // 0x0000000140E94C90
void sub_0000000140E94D70(Offsets_140E94C90** ppOffsets, const Source_140E94C90* pSource, unsigned short* pOut, unsigned int nCount);   // 0x0000000140E94D70
void sub_0000000140E94AD0(Offsets_140E94C90** ppOffsets, const Source_140E94C90* pSource, unsigned short* pOut, unsigned int nCount);   // 0x0000000140E94AD0
void sub_0000000140E94E50(Offsets_140E94C90** ppOffsets, const Source_140E94C90* pSource, unsigned short* pOut, unsigned int nCount);   // 0x0000000140E94E50

struct Items_140E941A0
{
    const Source_140E94C90* p;              // 0x00
    unsigned int nCount;                    // 0x08
};
struct Job_140E941A0
{
    int nKind;                              // 0x00
    unsigned int* pLong;                    // 0x08
    char pad10[0x08];
    unsigned short* pShort;                 // 0x18
    char pad20[0x08];
    unsigned int nRoom;                     // 0x28
    char pad2C[0x54];
    unsigned int nItems;                    // 0x80
    int nSorting;                           // 0x84
    Table_140E941A0 tTable;                 // 0x88
};
__forceinline void WriteLong(Table_140E941A0 tTable, const Source_140E94C90* pSource, unsigned int* pOut, unsigned int nCount)
{
    if (tTable.nPerItem == 0)
        return;
    if (tTable.nPerItem == 6)
        return sub_0000000140E94370((Offsets_140E94C90**)&tTable, pSource, pOut, nCount);
    if (tTable.nPerItem == 12)
    {
        if (((unsigned long long)pOut & 0xF) == 0)
            return sub_0000000140E94540((Offsets_140E94C90**)&tTable, pSource, pOut, nCount);
        return sub_0000000140E94630((Offsets_140E94C90**)&tTable, pSource, pOut, nCount);
    }
    if (tTable.nPerItem == 1)
        return sub_0000000140E947F0(nullptr, pSource, pOut, nCount);
    if (tTable.nPerItem == 3)
        return sub_0000000140E94450((Offsets_140E94C90**)&tTable, pSource, pOut, nCount);
    return sub_0000000140E94860((Offsets_140E94C90**)&tTable, pSource, pOut, nCount);
}
__forceinline void WriteShort(const Table_140E941A0& tTable, const Source_140E94C90* pSource, unsigned short* pOut, unsigned int nCount)
{
    if (nCount * tTable.nPerItem == 0)
        return;
    if (tTable.nPerItem == 6)
        return sub_0000000140E94900((Offsets_140E94C90**)&tTable, pSource, pOut, nCount);
    if (tTable.nPerItem == 12)
        return sub_0000000140E94C90((Offsets_140E94C90**)&tTable, pSource, pOut, nCount);
    if (tTable.nPerItem == 1)
        return sub_0000000140E94D70(nullptr, pSource, pOut, nCount);
    if (tTable.nPerItem == 3)
        return sub_0000000140E94AD0((Offsets_140E94C90**)&tTable, pSource, pOut, nCount);
    return sub_0000000140E94E50((Offsets_140E94C90**)&tTable, pSource, pOut, nCount);
}
// Writes the index buffer of sorted particles, as many as fit, the last ones when not all do.
// 0x0000000140E941A0
void sub_0000000140E941A0(Job_140E941A0* pJob, const Items_140E941A0* pItems)
{
    if (pJob->nSorting != 1 && pJob->nSorting != 2)
        return;
    const unsigned int nFit = pJob->nRoom / pJob->tTable.nPerItem;
    const unsigned int nCount = pJob->nItems < nFit ? pJob->nItems : nFit;
    const unsigned int nSkip = (pJob->nItems - nCount) & ~1;
    if (pJob->nKind == 2)
    {
        const Source_140E94C90* const pSource = pItems->p + nSkip;
        const Table_140E941A0 tTable = pJob->tTable;
        WriteLong(tTable, pSource, pJob->pLong, nCount);
    }
    else if (pJob->nKind == 1)
    {
        const Source_140E94C90* const pSource = pItems->p + nSkip;
        const Table_140E941A0 tTable = pJob->tTable;
        WriteShort(tTable, pSource, pJob->pShort, nCount);
    }
}
