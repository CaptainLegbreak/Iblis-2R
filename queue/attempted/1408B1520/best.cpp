struct Value_1408B1520
{
    unsigned long long a;
    unsigned long long b;
};

struct Record_1408B1520
{
    char pad00[0x70];
    Value_1408B1520 tValue;          // 0x70
    char pad80[0xD0 - 0x80];
};

// Sparse set with a packed entity list and records (EnTT-style storage).
struct Storage_1408B1520
{
    char pad00[0x08];
    unsigned int** ppPages;          // 0x08
    unsigned int** ppPagesEnd;       // 0x10
    char pad18[0x08];
    unsigned int* pDense;            // 0x20
    unsigned int* pDenseEnd;         // 0x28
    char pad30[0x08];
    Record_1408B1520* pRecords;      // 0x38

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

struct View_1408B1520
{
    Storage_1408B1520* pFirst;       // 0x00
    Storage_1408B1520* pSecond;      // 0x08
    void* pUnk10;                    // 0x10
    Storage_1408B1520* pLeading;     // 0x18
};

// 0x00000001408B1520
void sub_00000001408B1520(View_1408B1520* pView, Value_1408B1520* pOut)
{
    if (pView->pSecond == pView->pLeading)
    {
        Storage_1408B1520* pStorage = pView->pSecond;
        for (unsigned long long n = pView->pLeading ? pStorage->Size() : 0; n; --n)
        {
            unsigned int nEntity = pStorage->pDense[n - 1];
            if (pView->pFirst->Contains(nEntity))
                *pOut = pStorage->pRecords[n - 1].tValue;
        }
    }
    if (pView->pFirst == pView->pLeading)
    {
        Storage_1408B1520* pStorage = pView->pFirst;
        for (unsigned long long n = pView->pLeading ? pStorage->Size() : 0; n; --n)
        {
            unsigned int nEntity = pStorage->pDense[n - 1];
            Storage_1408B1520* pOther = pView->pSecond;
            if (pOther->Contains(nEntity))
                *pOut = pOther->pRecords[pOther->SparseRef(nEntity)].tValue;
        }
    }
}
