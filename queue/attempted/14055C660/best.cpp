// 0x000000014055C660  looks a record up by handle: page in bits 8-19, slot in the low byte; 0xFFFFF marks a free slot
struct Record_14055C660
{
    char aData[0x88];
};
struct Table_14055C660
{
    void* pUnk00;                           // 0x00
    unsigned int** ppPagesBegin;            // 0x08
    unsigned int** ppPagesEnd;              // 0x10
    char pad18[0x38 - 0x18];
    Record_14055C660* pRecords;                  // 0x38
};
struct Registry_140904140;
Registry_140904140* sub_000000014053B080(void* pContext);   // 0x000000014053B080

// 0x000000014055C660
Record_14055C660* sub_000000014055C660(void* pSource, unsigned int nHandle)
{
    Table_14055C660* pTable = (Table_14055C660*)sub_000000014053B080(pSource);
    unsigned long long nPage = ((unsigned long long)nHandle >> 8) & 0xFFF;
    if (nPage < (unsigned long long)(pTable->ppPagesEnd - pTable->ppPagesBegin))
    {
        unsigned int* pPage = pTable->ppPagesBegin[nPage];
        if (pPage && (pPage[(unsigned char)nHandle] & 0xFFFFF) != 0xFFFFF)
            return &pTable->pRecords[pPage[(unsigned char)nHandle]];
    }
    return nullptr;
}
