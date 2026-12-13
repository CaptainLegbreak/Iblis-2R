// 0x0000000140556610  looks a record up by handle: page in bits 8-19, slot in the low byte; 0xFFFFF marks a free slot
struct Record_140556610
{
    char aData[0x6A0];
};
struct Table_140556610
{
    void* pUnk00;                           // 0x00
    unsigned int** ppPagesBegin;            // 0x08
    unsigned int** ppPagesEnd;              // 0x10
    char pad18[0x38 - 0x18];
    Record_140556610* pRecords;                  // 0x38
};
void* sub_000000014058D370(void* pKey);   // 0x000000014058D370

// 0x0000000140556610
Record_140556610* sub_0000000140556610(void* pSource, unsigned int nHandle)
{
    Table_140556610* pTable = (Table_140556610*)sub_000000014058D370(pSource);
    unsigned long long nPage = ((unsigned long long)nHandle >> 8) & 0xFFF;
    if (nPage < (unsigned long long)(pTable->ppPagesEnd - pTable->ppPagesBegin))
    {
        unsigned int* pPage = pTable->ppPagesBegin[nPage];
        if (pPage && (pPage[(unsigned char)nHandle] & 0xFFFFF) != 0xFFFFF)
            return &pTable->pRecords[pPage[(unsigned char)nHandle]];
    }
    return nullptr;
}
