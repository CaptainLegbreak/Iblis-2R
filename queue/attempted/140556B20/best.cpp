// Looks up a handle in a paged table: bits 8-19 pick the page, the low byte the slot; 0xFFFFF marks a free slot.

struct Entry_140556B20
{
    char a00[0x68];
};

struct Handle_140556B20
{
    unsigned int nSlot : 8;
    unsigned int nPage : 12;
    unsigned int nSerial : 12;
};

struct Table_000000014058DB90
{
    void* p00;
    volatile unsigned int** ppPagesBegin;   // 0x08
    volatile unsigned int** ppPagesEnd;    // 0x10
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    Entry_140556B20* pEntries;     // 0x38
};

Table_000000014058DB90* sub_000000014058DB90();   // 0x000000014058DB90

// 0x0000000140556B20
Entry_140556B20* sub_0000000140556B20(void* pUnused, Handle_140556B20 hHandle)
{
    Table_000000014058DB90* pTable = sub_000000014058DB90();
    unsigned long long nPage = hHandle.nPage;
    if (nPage >= static_cast<unsigned long long>(pTable->ppPagesEnd - pTable->ppPagesBegin))
        return nullptr;
    volatile unsigned int* pPage = pTable->ppPagesBegin[nPage];
    if (!pPage)
        return nullptr;
    unsigned long long nSlot = hHandle.nSlot;
    if ((pPage[nSlot] & 0xFFFFF) == 0xFFFFF)
        return nullptr;
    return &pTable->pEntries[pPage[nSlot]];
}
