struct Result_00000001409A3DF0
{
    bool bMore;
    bool bFlag;
    int nCode;
};

struct Source_00000001409A3DF0
{
    char pad0[0xA8];
    void** pItems;
    unsigned int nItems;
};

struct Owner_00000001409A3DF0
{
    Result_00000001409A3DF0 GetItems(Source_00000001409A3DF0* pSource, unsigned int* pCount, void** pBuffer);
};

// Copies up to *pCount items into pBuffer and says whether more were left.
// 0x00000001409A3DF0
Result_00000001409A3DF0 Owner_00000001409A3DF0::GetItems(Source_00000001409A3DF0* pSource, unsigned int* pCount, void** pBuffer)
{
    void** pItems = pSource->pItems;
    unsigned int nItems = pSource->nItems;
    Result_00000001409A3DF0 tResult;
    if (pBuffer)
    {
        unsigned int nWanted = *pCount;
        *pCount = nWanted < nItems ? nWanted : nItems;
        for (unsigned int i = 0; i < *pCount; ++i)
            pBuffer[i] = pItems[i];
        tResult.bMore = nWanted < nItems;
    }
    else
    {
        *pCount = nItems;
        tResult.bMore = false;
    }
    tResult.bFlag = false;
    tResult.nCode = 0;
    return tResult;
}
