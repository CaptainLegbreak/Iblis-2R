typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }
extern "C" long _InterlockedCompareExchange(long volatile* pDestination, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" int __iso_volatile_load32(const volatile int* pAddress);
#pragma intrinsic(__iso_volatile_load32)

struct RefCount_140548190
{
    void* pVtbl;                            // 0x00
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    // Takes a use only while the count is non-zero (std::_Ref_count_base::_Incref_nz).
    bool IncrefNz()
    {
        long nCount = __iso_volatile_load32(reinterpret_cast<volatile int*>(&nUses));
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

// A pointer locked from a weak reference: copying it clears it when the object has expired.
struct SharedPtr_140548190
{
    void* pObject;
    RefCount_140548190* pRefCount;

    SharedPtr_140548190(const SharedPtr_140548190& other)
    {
        pObject = other.pObject;
        pRefCount = other.pRefCount;
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
};

struct Array_14057AF90
{
    SharedPtr_140548190* pData;                 // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

void sub_000000014057AF90(Array_14057AF90* pArray, unsigned long long nRequired);   // 0x000000014057AF90

// Appends a copy of tValue, which may be an element of the array itself (it is found again after growing).
// 0x000000014057AEB0
void sub_000000014057AEB0(Array_14057AF90* pThis, const SharedPtr_140548190& tValue)
{
    long long nIndex = &tValue - pThis->pData;
    if (pThis->nCount == pThis->nCapacity)
        sub_000000014057AF90(pThis, pThis->nCapacity + 1);
    SharedPtr_140548190* pEnd = pThis->pData + pThis->nCount;
    if ((unsigned long long)nIndex < pThis->nCount)
        new (pEnd) SharedPtr_140548190(pThis->pData[nIndex]);
    else
        new (pEnd) SharedPtr_140548190(tValue);
    ++pThis->nCount;
}
