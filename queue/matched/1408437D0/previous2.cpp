// Appends a shared pointer, growing by one slot when full, and adds a reference; a value that lives inside the
// array itself is re-read from its new place after the grow.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Shared_1408437D0
{
    volatile long nRefs;                    // 0x00
};

struct OwnerArray_140844020
{
    Shared_1408437D0** pData;               // 0x00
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
struct Ptr_1408437D0
{
    Shared_1408437D0* pShared;
    Ptr_1408437D0(Shared_1408437D0* p) : pShared(p)
    {
        if (pShared)
            _InterlockedExchangeAdd(&pShared->nRefs, 1);
    }
};

void sub_0000000140844020(OwnerArray_140844020* pArray, unsigned long long nCount);   // 0x0000000140844020

// 0x00000001408437D0
void sub_00000001408437D0(OwnerArray_140844020* pArray, Shared_1408437D0* const& pValue)
{
    unsigned long long nIndex = &pValue - pArray->pData;
    if (pArray->nCount == pArray->nCapacity)
        sub_0000000140844020(pArray, pArray->nCapacity + 1);
    Shared_1408437D0** pSlot = &pArray->pData[pArray->nCount];
    Ptr_1408437D0* pPtr = reinterpret_cast<Ptr_1408437D0*>(pSlot);
    if (nIndex < pArray->nCount)
        new (pPtr) Ptr_1408437D0(pArray->pData[nIndex]);
    else
        new (pPtr) Ptr_1408437D0(pValue);
    ++pArray->nCount;
}
