// Binary search: returns the first record whose id is not less than the key (records are sorted by id).

struct Record_140538160
{
    unsigned long long nId;                 // 0x00
    char aUnk08[0x2B0 - 0x08];
};

struct RecordArray_140538160
{
    Record_140538160* pRecords;             // 0x00
    unsigned long long nCount;              // 0x08
};

// 0x0000000140538160
Record_140538160* sub_0000000140538160(const RecordArray_140538160* pArray, const unsigned long long* pKey)
{
    Record_140538160* pFirst = pArray->pRecords;
    Record_140538160* pLast = pFirst + pArray->nCount;
    while (pFirst != pLast)
    {
        Record_140538160* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nId < *pKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}
