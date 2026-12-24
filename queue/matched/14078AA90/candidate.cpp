extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

struct Shared_14078AA90
{
    void* pVtbl;                // 0x00
    long volatile nRefs;        // 0x08
};

struct Array_14078B190
{
    Shared_14078AA90** pData;   // 0x00
    unsigned int nCount;        // 0x08
    unsigned int nCapacity;     // 0x0C
};

bool sub_000000014078B190(Array_14078B190* pArray, unsigned int nNewSize);   // 0x000000014078B190

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Ref_14078AA90
{
    Shared_14078AA90* pShared;
    Ref_14078AA90(const Ref_14078AA90& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedIncrement(&pShared->nRefs);
    }
};

// Map visitor: appends a reference to each value to the array and returns false so the walk goes on.
// 0x000000014078AA90
bool sub_000000014078AA90(Array_14078B190* pArray, const Ref_14078AA90* pValue, const void* pKey)
{
    unsigned int nCount = pArray->nCount;
    if (nCount < pArray->nCapacity || sub_000000014078B190(pArray, nCount + 1))
    {
        Shared_14078AA90** pSlot = &pArray->pData[nCount];
        pArray->nCount = nCount + 1;
        new (pSlot) Ref_14078AA90(*pValue);
    }
    return false;
}
