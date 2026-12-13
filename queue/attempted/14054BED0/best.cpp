// Looks up a handle in a paged table: bits 8-19 pick the page, the low byte the slot; 0xFFFFF marks a free slot.

struct Entry_14054BED0
{
    void* p00;
    void* p08;
};

struct Table_0000000140580010
{
    void* p00;
    volatile unsigned int** ppPagesBegin;   // 0x08
    volatile unsigned int** ppPagesEnd;    // 0x10
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    Entry_14054BED0* pEntries;     // 0x38
};

Table_0000000140580010* sub_0000000140580010();   // 0x0000000140580010

// 0x000000014054BED0
Entry_14054BED0* sub_000000014054BED0(void* pUnused, unsigned int hHandle)
{
    Table_0000000140580010* pTable = sub_0000000140580010();
    unsigned int nPage = (hHandle >> 8) & 0xFFF;
    if (nPage >= static_cast<unsigned long long>(pTable->ppPagesEnd - pTable->ppPagesBegin))
        return nullptr;
    volatile unsigned int* pPage = pTable->ppPagesBegin[nPage];
    if (!pPage)
        return nullptr;
    unsigned char nSlot = static_cast<unsigned char>(hHandle);
    if ((pPage[nSlot] & 0xFFFFF) == 0xFFFFF)
        return nullptr;
    return &pTable->pEntries[pPage[nSlot]];
}
