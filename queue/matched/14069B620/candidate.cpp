struct Array_000000014009C390
{
    int* pData;                                 // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
void sub_000000014009C760(Array_000000014009C390* pArray, unsigned long long nCapacity);   // 0x000000014009C760

struct Pair_1406786A0
{
    unsigned int nFirst;                    // 0x00
    unsigned int nSecond;                   // 0x04
};
struct Array_1406786A0
{
    Pair_1406786A0* pData;                      // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
void sub_00000001406786A0(Array_1406786A0* pArray, unsigned long long nRequired);   // 0x00000001406786A0

struct Vector_140534580
{
    unsigned int* pFirst;                   // 0x00
    unsigned int* pLast;                    // 0x08
    unsigned int* pEnd;                     // 0x10

    unsigned long long size() const { return pLast - pFirst; }
};
void sub_0000000140534580(Vector_140534580* self, unsigned long long nCount);   // 0x0000000140534580

// The part of EnTT's registry this unit reads.
struct Registry_14069B620
{
    char a00[0x30];                         // 0x00
    Vector_140534580 vEntities;             // 0x30
    char a48[0x18];                         // 0x48
    unsigned int nDestroyed;                // 0x60

    template <class F> __forceinline void Each(F fn) const
    {
        if ((nDestroyed & 0xFFFFF) == 0xFFFFF)
        {
            for (unsigned long long nPos = vEntities.size(); nPos; --nPos)
                fn(vEntities.pFirst[nPos - 1]);
        }
        else
        {
            for (unsigned long long nPos = vEntities.size(); nPos; --nPos)
            {
                const unsigned int nEntity = vEntities.pFirst[nPos - 1];
                if ((nEntity & 0xFFFFF) == nPos - 1)
                    fn(nEntity);
            }
        }
    }
};
struct Source_14069B740 : Registry_14069B620 {};
int sub_000000014050DC70(Source_14069B740* pSource);   // 0x000000014050DC70

inline void Push_14069B740(Array_000000014009C390* pArray, const int& nValue)
{
    unsigned long long nIndex = &nValue - pArray->pData;
    if (pArray->nCount == pArray->nCapacity)
        sub_000000014009C760(pArray, pArray->nCapacity + 1);
    int* pSlot = &pArray->pData[pArray->nCount];
    if (nIndex < pArray->nCount)
        *pSlot = pArray->pData[nIndex];
    else
        *pSlot = nValue;
    ++pArray->nCount;
}

inline void Emplace_14069B740(Array_1406786A0* pArray, unsigned int nFirst, unsigned int nSecond)
{
    if (pArray->nCount == pArray->nCapacity)
        sub_00000001406786A0(pArray, pArray->nCapacity + 1);
    Pair_1406786A0* pSlot = &pArray->pData[pArray->nCount];
    pSlot->nSecond = nSecond;
    pSlot->nFirst = nFirst;
    ++pArray->nCount;
}

// The remap being built: each id the filter accepts gets a new id from the source; the new ids and the
// old-to-new pairs are appended.
struct Remap_14069B740
{
    Registry_14069B620* pOwner;                           // 0x00
    Source_14069B740* pSource;              // 0x08
    Array_1406786A0 tPairs;                 // 0x10
    Array_000000014009C390 tIds;            // 0x28

    void sub_000000014069B620(bool (*pfnFilter)(void* pOwner, int nId, void* pArg), void* pArg);
};

typedef bool (*Filter_14069B740)(void* pOwner, int nId, void* pArg);

struct Visitor_14069B740
{
    Filter_14069B740* ppFilter;             // 0x00
    Remap_14069B740* pRemap;                // 0x08
    void** ppArg;                           // 0x10
    void operator()(int nId) const;
};

// 0x000000014069B740
__declspec(noinline) void Visitor_14069B740::operator()(int nId) const
{
    const Filter_14069B740 pfnFilter = *ppFilter;
    if (pfnFilter(pRemap->pOwner, nId, *ppArg))
    {
        const int nNewId = sub_000000014050DC70(pRemap->pSource);
        Push_14069B740(&pRemap->tIds, nNewId);
        Emplace_14069B740(&pRemap->tPairs, nId, nNewId);
    }
}

// Makes room for the new ids, then visits every living entity of the owner.
// 0x000000014069B620
void Remap_14069B740::sub_000000014069B620(bool (*pfnFilter)(void* pOwner, int nId, void* pArg), void* pArg)
{
    Vector_140534580& vNew = pSource->vEntities;
    sub_0000000140534580(&vNew, pOwner->vEntities.size() + vNew.size());
    sub_00000001406786A0(&tPairs, pOwner->vEntities.size());
    sub_000000014009C760(&tIds, pOwner->vEntities.size());
    Visitor_14069B740 tVisitor;
    tVisitor.ppFilter = &pfnFilter;
    tVisitor.pRemap = this;
    tVisitor.ppArg = &pArg;
    pOwner->Each(tVisitor);
}
