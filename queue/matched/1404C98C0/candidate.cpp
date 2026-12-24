// Binary search: returns the first record whose id is not less than the key (records are sorted by id).

struct Record_1404C98C0
{
    unsigned long long nId;                 // 0x00
    char aUnk08[0x2B0 - 0x08];
};

struct RecordArray_1404C98C0
{
    Record_1404C98C0* pRecords;             // 0x00
    unsigned long long nCount;              // 0x08
};

// 0x00000001404C98C0
Record_1404C98C0* sub_00000001404C98C0(const RecordArray_1404C98C0* pArray, const unsigned long long* pKey)
{
    Record_1404C98C0* pFirst = pArray->pRecords;
    Record_1404C98C0* pLast = pFirst + pArray->nCount;
    while (pFirst != pLast)
    {
        Record_1404C98C0* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nId < *pKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}
