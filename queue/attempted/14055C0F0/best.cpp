// 0x000000014055C0F0  looks a record up by handle: page in bits 8-19, slot in the low byte; 0xFFFFF marks a free slot
struct Record_14055C0F0
{
    char aData[0xD8];
};
struct Table_14055C0F0
{
    void* pUnk00;                           // 0x00
    unsigned int** ppPagesBegin;            // 0x08
    unsigned int** ppPagesEnd;              // 0x10
    char pad18[0x38 - 0x18];
    Record_14055C0F0* pRecords;                  // 0x38
};
void* sub_000000014058F5A0(void* pKey);   // 0x000000014058F5A0

// 0x000000014055C0F0
Record_14055C0F0* sub_000000014055C0F0(void* pSource, unsigned int nHandle)
{
    Table_14055C0F0* pTable = (Table_14055C0F0*)sub_000000014058F5A0(pSource);
    unsigned long long nPage = ((unsigned long long)nHandle >> 8) & 0xFFF;
    if (nPage < (unsigned long long)(pTable->ppPagesEnd - pTable->ppPagesBegin))
    {
        unsigned int* pPage = pTable->ppPagesBegin[nPage];
        if (pPage)
        {
            volatile unsigned int* pEntries = pPage;
            unsigned long long nSlot = (unsigned char)nHandle;
            if ((pEntries[nSlot] & 0xFFFFF) != 0xFFFFF)
                return &pTable->pRecords[pEntries[nSlot]];
        }
    }
    return nullptr;
}
