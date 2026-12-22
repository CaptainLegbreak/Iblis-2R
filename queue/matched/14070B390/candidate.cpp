struct Array_00000001400AD110
{
    int* pData;                                 // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
void sub_00000001400AD4E0(Array_00000001400AD110* pArray, unsigned long long nCapacity);   // 0x00000001400AD4E0

struct Pair_1406E82D0
{
    unsigned int nFirst;                    // 0x00
    unsigned int nSecond;                   // 0x04
};
struct Array_1406E82D0
{
    Pair_1406E82D0* pData;                      // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
void sub_00000001406E82D0(Array_1406E82D0* pArray, unsigned long long nRequired);   // 0x00000001406E82D0

struct Source_14070B390;
int sub_000000014057C680(Source_14070B390* pSource);   // 0x000000014057C680

inline void Push_14070B390(Array_00000001400AD110* pArray, const int& nValue)
{
    unsigned long long nIndex = &nValue - pArray->pData;
    if (pArray->nCount == pArray->nCapacity)
        sub_00000001400AD4E0(pArray, pArray->nCapacity + 1);
    int* pSlot = &pArray->pData[pArray->nCount];
    if (nIndex < pArray->nCount)
        *pSlot = pArray->pData[nIndex];
    else
        *pSlot = nValue;
    ++pArray->nCount;
}

inline void Emplace_14070B390(Array_1406E82D0* pArray, unsigned int nFirst, unsigned int nSecond)
{
    if (pArray->nCount == pArray->nCapacity)
        sub_00000001406E82D0(pArray, pArray->nCapacity + 1);
    Pair_1406E82D0* pSlot = &pArray->pData[pArray->nCount];
    pSlot->nSecond = nSecond;
    pSlot->nFirst = nFirst;
    ++pArray->nCount;
}

// The remap being built: each id the filter accepts gets a new id from the source; the new ids and the
// old-to-new pairs are appended.
struct Remap_14070B390
{
    void* pOwner;                           // 0x00
    Source_14070B390* pSource;              // 0x08
    Array_1406E82D0 tPairs;                 // 0x10
    Array_00000001400AD110 tIds;            // 0x28
};

typedef bool (*Filter_14070B390)(void* pOwner, int nId, void* pArg);

struct Visitor_14070B390
{
    Filter_14070B390* ppFilter;             // 0x00
    Remap_14070B390* pRemap;                // 0x08
    void** ppArg;                           // 0x10
    void operator()(int nId) const;
};

// 0x000000014070B390
void Visitor_14070B390::operator()(int nId) const
{
    const Filter_14070B390 pfnFilter = *ppFilter;
    if (pfnFilter(pRemap->pOwner, nId, *ppArg))
    {
        const int nNewId = sub_000000014057C680(pRemap->pSource);
        Push_14070B390(&pRemap->tIds, nNewId);
        Emplace_14070B390(&pRemap->tPairs, nId, nNewId);
    }
}
