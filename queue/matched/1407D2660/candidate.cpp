// Appends a shared pointer, growing by one slot when full, and adds a reference; a value that lives inside the
// array itself is re-read from its new place after the grow.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Shared_1407D2660
{
    volatile long nRefs;                    // 0x00
};

struct OwnerArray_1407D2EB0
{
    Shared_1407D2660** pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
struct Ptr_1407D2660
{
    Shared_1407D2660* pShared;
    Ptr_1407D2660(Shared_1407D2660* p) : pShared(p)
    {
        if (pShared)
            _InterlockedExchangeAdd(&pShared->nRefs, 1);
    }
};

void sub_00000001407D2EB0(OwnerArray_1407D2EB0* pArray, unsigned long long nCount);   // 0x00000001407D2EB0

// 0x00000001407D2660
void sub_00000001407D2660(OwnerArray_1407D2EB0* pArray, Shared_1407D2660* const& pValue)
{
    unsigned long long nIndex = &pValue - pArray->pData;
    if (pArray->nCount == pArray->nCapacity)
        sub_00000001407D2EB0(pArray, pArray->nCapacity + 1);
    Shared_1407D2660** pSlot = &pArray->pData[pArray->nCount];
    Ptr_1407D2660* pPtr = reinterpret_cast<Ptr_1407D2660*>(pSlot);
    if (nIndex < pArray->nCount)
        new (pPtr) Ptr_1407D2660(pArray->pData[nIndex]);
    else
        new (pPtr) Ptr_1407D2660(pValue);
    ++pArray->nCount;
}
