extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

struct Shared_1407FBBB0
{
    void* pVtbl;                // 0x00
    long volatile nRefs;        // 0x08
};

struct Array_1407FBBB0
{
    Shared_1407FBBB0** pData;   // 0x00
    unsigned int nCount;        // 0x08
    unsigned int nCapacity;     // 0x0C
};

bool sub_00000001407FC2B0(Array_1407FBBB0* pArray, unsigned int nNewCapacity);   // 0x00000001407FC2B0

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Ref_1407FBBB0
{
    Shared_1407FBBB0* pShared;
    Ref_1407FBBB0(const Ref_1407FBBB0& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedIncrement(&pShared->nRefs);
    }
};

// Map visitor: appends a reference to each value to the array and returns false so the walk goes on.
// 0x00000001407FBBB0
bool sub_00000001407FBBB0(Array_1407FBBB0* pArray, const Ref_1407FBBB0* pValue, const void* pKey)
{
    unsigned int nCount = pArray->nCount;
    if (nCount < pArray->nCapacity || sub_00000001407FC2B0(pArray, nCount + 1))
    {
        Shared_1407FBBB0** pSlot = &pArray->pData[nCount];
        pArray->nCount = nCount + 1;
        new (pSlot) Ref_1407FBBB0(*pValue);
    }
    return false;
}
