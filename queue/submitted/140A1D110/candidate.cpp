struct Result_140A1D110
{
    bool bMore;   // 0x00: more items than fitted
    bool b01;     // 0x01
    int n04;      // 0x04
};

struct List_140A1D110
{
    char pad00[0x270];
    void** pItems;          // 0x270
    unsigned int nItems;    // 0x278

    Result_140A1D110 GetItems(unsigned int* pCount, void** pOut);
};

// Copies up to *pCount items into pOut and reports whether some were left out; with no buffer it only reports the count.
// 0x0000000140A1D110
Result_140A1D110 List_140A1D110::GetItems(unsigned int* pCount, void** pOut)
{
    void** pItems = this->pItems;
    unsigned int nItems = this->nItems;
    bool bMore;
    if (pOut)
    {
        unsigned int nWanted = *pCount;
        *pCount = nWanted < nItems ? nWanted : nItems;
        for (unsigned int i = 0; i < *pCount; ++i)
            pOut[i] = pItems[i];
        bMore = nWanted < nItems;
    }
    else
    {
        *pCount = nItems;
        bMore = false;
    }
    Result_140A1D110 tResult;
    tResult.bMore = bMore;
    tResult.b01 = false;
    tResult.n04 = 0;
    return tResult;
}
