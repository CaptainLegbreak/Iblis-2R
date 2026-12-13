// 0x00000001405641E0  looks a record up by handle: page in bits 8-19, slot in the low byte; 0xFFFFF marks a free slot
struct Record_1405641E0
{
    char aData[0xD0];
};
struct Table_1405641E0
{
    void* pUnk00;                           // 0x00
    unsigned int** ppPagesBegin;            // 0x08
    unsigned int** ppPagesEnd;              // 0x10
    char pad18[0x38 - 0x18];
    Record_1405641E0* pRecords;                  // 0x38
};
void* sub_0000000140593AE0(void* pObject);   // 0x0000000140593AE0

// 0x00000001405641E0
Record_1405641E0* sub_00000001405641E0(void* pSource, unsigned int nHandle)
{
    Table_1405641E0* pTable = (Table_1405641E0*)sub_0000000140593AE0(pSource);
    unsigned long long nPage = ((unsigned long long)nHandle >> 8) & 0xFFF;
    if (nPage < (unsigned long long)(pTable->ppPagesEnd - pTable->ppPagesBegin))
    {
        unsigned int* pPage = pTable->ppPagesBegin[nPage];
        if (pPage && (pPage[(unsigned char)nHandle] & 0xFFFFF) != 0xFFFFF)
            return &pTable->pRecords[pPage[(unsigned char)nHandle]];
    }
    return nullptr;
}
