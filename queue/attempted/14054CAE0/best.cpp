// Looks up a handle in a paged table: bits 8-19 pick the page, the low byte the slot; 0xFFFFF marks a free slot.

struct Entry_14054CAE0
{
    void* p00;
    void* p08;
};

struct Handle_14054CAE0
{
    unsigned int nSlot : 8;
    unsigned int nPage : 12;
    unsigned int nSerial : 12;
};

struct Table_00000001405805A0
{
    void* p00;
    volatile unsigned int** ppPagesBegin;   // 0x08
    volatile unsigned int** ppPagesEnd;    // 0x10
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    Entry_14054CAE0* pEntries;     // 0x38
};

Table_00000001405805A0* sub_00000001405805A0();   // 0x00000001405805A0

// 0x000000014054CAE0
Entry_14054CAE0* sub_000000014054CAE0(void* pUnused, Handle_14054CAE0 hHandle)
{
    Table_00000001405805A0* pTable = sub_00000001405805A0();
    unsigned long long nPage = hHandle.nPage;
    if (nPage >= static_cast<unsigned long long>(pTable->ppPagesEnd - pTable->ppPagesBegin))
        return nullptr;
    volatile unsigned int* pPage = pTable->ppPagesBegin[nPage];
    if (!pPage)
        return nullptr;
    unsigned long long nOffset = hHandle.nSlot * sizeof(unsigned int);
    volatile unsigned int* pSlot = reinterpret_cast<volatile unsigned int*>(reinterpret_cast<volatile char*>(pPage) + nOffset);
    if ((*pSlot & 0xFFFFF) == 0xFFFFF)
        return nullptr;
    return &pTable->pEntries[*pSlot];
}
