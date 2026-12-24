struct Value_140840120
{
    unsigned long long a;
    unsigned long long b;
};

struct Record_140840120
{
    char pad00[0x70];
    Value_140840120 tValue;          // 0x70
    char pad80[0xD0 - 0x80];
};

// Sparse set with a packed entity list and records (EnTT-style storage).
struct Storage_140840120
{
    char pad00[0x08];
    unsigned int** ppPages;          // 0x08
    unsigned int** ppPagesEnd;       // 0x10
    char pad18[0x08];
    unsigned int* pDense;            // 0x20
    unsigned int* pDenseEnd;         // 0x28
    char pad30[0x08];
    Record_140840120* pRecords;      // 0x38

    unsigned long long Size() const { return pDenseEnd - pDense; }
    unsigned int& SparseRef(unsigned int nEntity) const
    {
        return ppPages[((unsigned long long)nEntity >> 8) & 0xFFF][nEntity & 0xFF];
    }
    bool Contains(unsigned int nEntity) const
    {
        const unsigned long long nPage = ((unsigned long long)nEntity >> 8) & 0xFFF;
        return nPage < (unsigned long long)(ppPagesEnd - ppPages) && ppPages[nPage] && (ppPages[nPage][nEntity & 0xFF] & 0xFFFFF) != 0xFFFFF;
    }
};

struct View_140840120
{
    Storage_140840120* pFirst;       // 0x00
    Storage_140840120* pSecond;      // 0x08
    void* pUnk10;                    // 0x10
    Storage_140840120* pLeading;     // 0x18
};

// 0x0000000140840120
void sub_0000000140840120(View_140840120* pView, Value_140840120* pOut)
{
    if (pView->pSecond == pView->pLeading)
    {
        Storage_140840120* pStorage = pView->pSecond;
        for (unsigned long long n = pView->pLeading ? pStorage->Size() : 0; n; --n)
        {
            unsigned int nEntity = pStorage->pDense[n - 1];
            if (pView->pFirst->Contains(nEntity))
                *pOut = pStorage->pRecords[n - 1].tValue;
        }
    }
    if (pView->pFirst == pView->pLeading)
    {
        Storage_140840120* pStorage = pView->pFirst;
        for (unsigned long long n = pView->pLeading ? pStorage->Size() : 0; n; --n)
        {
            unsigned int nEntity = pStorage->pDense[n - 1];
            Storage_140840120* pOther = pView->pSecond;
            if (pOther->Contains(nEntity))
                *pOut = pOther->pRecords[pOther->SparseRef(nEntity)].tValue;
        }
    }
}
