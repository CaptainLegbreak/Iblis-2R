struct Record_140557650
{
    unsigned char aData[0x20];
};

struct Table_140557650
{
    void* pUnknown00;
    volatile unsigned int** ppPagesBegin;    // 0x08
    volatile unsigned int** ppPagesEnd;      // 0x10
    unsigned char aUnknown18[0x20];
    Record_140557650* pRecords;     // 0x38
};

Table_140557650* sub_000000014058E5E0(void* pOwner);   // 0x000000014058E5E0

// Resolves a handle (page in bits 8-19, slot in the low byte) to its record, or null when the slot is empty.
// 0x0000000140557650
Record_140557650* sub_0000000140557650(void* pOwner, unsigned int nHandle)
{
    Table_140557650* pTable = sub_000000014058E5E0(pOwner);
    unsigned long long nPage = (nHandle >> 8) & 0xFFF;
    if (nPage < (unsigned long long)(pTable->ppPagesEnd - pTable->ppPagesBegin))
    {
        volatile unsigned int* pPage = pTable->ppPagesBegin[nPage];
        if (pPage)
        {
            unsigned char nSlot = (unsigned char)nHandle;
            if ((pPage[nSlot] & 0xFFFFF) != 0xFFFFF)
                return &pTable->pRecords[pPage[nSlot]];
        }
    }
    return nullptr;
}
