struct Entry_140556950 { char aData[0xD0]; };

struct Table_140556950
{
    char unk0x00[0x8];
    volatile unsigned int** pPagesBegin;             // 0x08
    volatile unsigned int** pPagesEnd;               // 0x10
    char unk0x18[0x38 - 0x18];
    Entry_140556950* pEntries;              // 0x38
};

Table_140556950* sub_0000000140580D80(void* pOwner);   // 0x0000000140580D80
Entry_140556950* sub_0000000140556510(Table_140556950* pTable, void* pOwner, unsigned int nHandle);   // 0x0000000140556510

// 0x0000000140556950
Entry_140556950* sub_0000000140556950(void* pOwner, unsigned int nHandle)
{
    Table_140556950* pTable = sub_0000000140580D80(pOwner);
    unsigned long long nPage = (nHandle >> 8) & 0xFFF;
    if (nPage < (unsigned long long)(pTable->pPagesEnd - pTable->pPagesBegin))
    {
        volatile unsigned int* pPage = pTable->pPagesBegin[nPage];
        if (pPage && (pPage[nHandle & 0xFF] & 0xFFFFF) != 0xFFFFF)
            return &pTable->pEntries[pPage[nHandle & 0xFF]];
    }
    return sub_0000000140556510(pTable, pOwner, nHandle);
}
