// 0x000000014054CA70  looks a record up by handle: page in bits 8-19, slot in the low byte; 0xFFFFF marks a free slot
struct Record_14054CA70
{
    char aData[0xD0];
};
struct Table_14054CA70
{
    void* pUnk00;                           // 0x00
    unsigned int** ppPagesBegin;            // 0x08
    unsigned int** ppPagesEnd;              // 0x10
    char pad18[0x38 - 0x18];
    Record_14054CA70* pRecords;                  // 0x38
};
struct Table_140644A30;
Table_140644A30* sub_00000001401B2D50(void* pSource);   // 0x00000001401B2D50

// 0x000000014054CA70
Record_14054CA70* sub_000000014054CA70(void* pSource, unsigned int nHandle)
{
    Table_14054CA70* pTable = (Table_14054CA70*)sub_00000001401B2D50(pSource);
    unsigned long long nPage = ((unsigned long long)nHandle >> 8) & 0xFFF;
    if (nPage < (unsigned long long)(pTable->ppPagesEnd - pTable->ppPagesBegin))
    {
        unsigned int* pPage = pTable->ppPagesBegin[nPage];
        if (pPage && (pPage[(unsigned char)nHandle] & 0xFFFFF) != 0xFFFFF)
            return &pTable->pRecords[pPage[(unsigned char)nHandle]];
    }
    return nullptr;
}
