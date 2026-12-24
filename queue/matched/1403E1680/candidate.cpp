template <class T> struct OneMember { T v; };
struct Seed_1403E1680 { unsigned int nLow; unsigned int nHigh; };
struct Entry_1403E1680
{
    int nId;
    unsigned char bAlways;
    unsigned char pad5[7];
    int nWeight;
    int nUnk10;
    int nMax;
};
struct Table_1403E1680
{
    void* pUnk0;
    void* pUnk8;
    Entry_1403E1680* pEntries;
    unsigned long long nCount;
};
struct Value_1403E2610;
struct Map_1403E2610
{
    Value_1403E2610* Get(const unsigned long long& nKey);   // 0x00000001403E2610
};

static __forceinline bool IsAvailable(Map_1403E2610* pCounts, Entry_1403E1680* pEntry)
{
    int* pUsed = reinterpret_cast<int*>(pCounts->Get(reinterpret_cast<unsigned long long>(pEntry)));
    return pEntry->nMax <= 0 || *pUsed < pEntry->nMax;
}

static __forceinline unsigned int RollMax(Seed_1403E1680* pSeed, int nMax)
{
    Seed_1403E1680* const& rpSeed = pSeed;
    unsigned long long n = (unsigned long long)rpSeed->nLow * 0x6AC690C5ull + rpSeed->nHigh;
    unsigned int nResult;
    if (nMax & (nMax - 1))
        nResult = (unsigned int)n % (unsigned int)nMax;
    else
        nResult = (unsigned int)n & (nMax - 1);
    rpSeed->nHigh = (unsigned int)(n >> 32);
    rpSeed->nLow = (unsigned int)n;
    return nResult;
}

// 0x00000001403E1680
Entry_1403E1680* sub_00000001403E1680(Table_1403E1680* pTable, Seed_1403E1680* pSeed, Map_1403E2610* pCounts)
{
    int nTotal = 0;
    for (unsigned long long i = 0; i < pTable->nCount; ++i)
    {
        Entry_1403E1680* pEntry = &pTable->pEntries[i];
        if (IsAvailable(pCounts, pEntry))
        {
            if (pEntry->bAlways)
                return pEntry;
            nTotal += pEntry->nWeight;
        }
    }
    if (nTotal <= 0)
        return nullptr;

    unsigned int nRoll = RollMax(pSeed, nTotal);

    for (OneMember<unsigned long long> i = { 0 }; i.v < pTable->nCount; ++i.v)
    {
        Entry_1403E1680* pEntry = &pTable->pEntries[i.v];
        if (IsAvailable(pCounts, pEntry))
        {
            if ((int)nRoll < pEntry->nWeight)
                return pEntry;
            nRoll -= pEntry->nWeight;
        }
    }
    return nullptr;
}
