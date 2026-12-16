struct Result_0000000140A16A00
{
    bool bMore;
    bool bFlag;
    int nCode;
};

struct Source_0000000140A16A00
{
    char pad0[0xA8];
    void** pItems;
    unsigned int nItems;
};

struct Owner_0000000140A16A00
{
    Result_0000000140A16A00 GetItems(Source_0000000140A16A00* pSource, unsigned int* pCount, void** pBuffer);
};

// Copies up to *pCount items into pBuffer and says whether more were left.
// 0x0000000140A16A00
Result_0000000140A16A00 Owner_0000000140A16A00::GetItems(Source_0000000140A16A00* pSource, unsigned int* pCount, void** pBuffer)
{
    void** pItems = pSource->pItems;
    unsigned int nItems = pSource->nItems;
    Result_0000000140A16A00 tResult;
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
