struct Entry_140A03AC0
{
    unsigned int nKey;                      // 0x00, top bit is a flag
    unsigned int nValue;                    // 0x04
};
struct Table_140A03AC0
{
    char unk0x00[0x18];
    unsigned int nCount;                    // 0x18
    Entry_140A03AC0* pEntries;              // 0x20
};

// 0x0000000140A03AC0
unsigned int sub_0000000140A03AC0(const Table_140A03AC0* pTable, unsigned int nKey)
{
    const Entry_140A03AC0* pLow = pTable->pEntries;
    const Entry_140A03AC0* pHigh = pLow + ((unsigned __int64)pTable->nCount - 1);
    const Entry_140A03AC0* pFound = 0;
    while (pLow <= pHigh)
    {
        const Entry_140A03AC0* pMid = pLow + ((pHigh - pLow) >> 1);
        unsigned int nMidKeyLocal = pMid->nKey;
    unsigned int& nMidKey = nMidKeyLocal;
        if (nMidKey == nKey)
        {
            pFound = pMid;
            break;
        }
        nMidKey &= 0x7FFFFFFF;
        pFound = (nMidKey == nKey) ? pMid : pFound;
        if (pLow == pHigh)
            break;
        if (nMidKey < nKey)
            pLow = pMid + 1;
        else
            pHigh = pMid - 1;
    }
    return pFound ? pFound->nValue : 0;
}
