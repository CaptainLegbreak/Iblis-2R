
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// std::atomic as the compiler sees it: a plain access and a barrier the compiler may not move memory accesses across.
template<class T> struct Atomic
{
    T tValue;

    __forceinline operator T() const
    {
        _ReadWriteBarrier();
        const T t = tValue;
        _ReadWriteBarrier();
        return t;
    }
    __forceinline T operator=(T t)
    {
        _ReadWriteBarrier();
        tValue = t;
        _ReadWriteBarrier();
        return t;
    }
    __forceinline T volatile* operator&() { return &tValue; }
    __forceinline T const volatile* operator&() const { return &tValue; }
};
struct Data_140D5C0E0
{
    char pad0[8];
    Atomic<long> nCount;                    // 0x08
};

struct Source_140D5C0E0
{
    void* pHandle;                          // 0x00
    char pad08[0x10 - 0x08];
    int nUnit;                              // 0x10
    int nPosition;                          // 0x14
};

struct Entry_140D5C0E0
{
    char pad0[8];
    Data_140D5C0E0* pData;                        // 0x08
    Source_140D5C0E0* pSource;                    // 0x10
};

// A reference to an entry.
struct EntryRef_140D5C0E0
{
    Entry_140D5C0E0* pEntry;

    bool IsEmpty() const { return pEntry->pData ? pEntry->pData->nCount == 0 : true; }
    Source_140D5C0E0* GetSource() const { return pEntry->pSource; }
};

struct OwnerVtbl_140D5C0E0
{
    void* apSlots00[54];
    bool (*pfnNeedsRefresh)(struct Owner_140D593E0* pOwner, EntryRef_140D5C0E0* pRef);   // 0x1B0
};

struct Owner_140D593E0
{
    OwnerVtbl_140D5C0E0* pVtbl;                   // 0x00
};
struct EntryRef_140D593E0;
bool sub_0000000140D593E0(Owner_140D593E0* pOwner, EntryRef_140D593E0* pRef, int nMode);   // 0x0000000140D593E0
int sub_0000000140D59830(void* pUnused, int nTimeUnit);   // 0x0000000140D59830
int sub_0000000140D80350(unsigned long long pHandle, int* pPosition, int nUnit);   // 0x0000000140D80350

// The read itself, for a source that is there.
inline bool ReadPosition(Owner_140D593E0* pOwner, EntryRef_140D5C0E0* pRef, Source_140D5C0E0* pSource, int* pPosition, int nTimeUnit)
{
    int nUnit = sub_0000000140D59830(pOwner, nTimeUnit);
    auto pfnNeedsRefresh = pOwner->pVtbl->pfnNeedsRefresh;
    if (!pfnNeedsRefresh(pOwner, pRef))
    {
        if (nUnit == pSource->nUnit)
        {
            *pPosition = pSource->nPosition;
            return true;
        }
        return false;
    }
    int nError = sub_0000000140D80350((unsigned long long)pSource->pHandle, pPosition, nUnit);
    if (nError == 0)
    {
        pSource->nPosition = *pPosition;
        pSource->nUnit = nUnit;
    }
    return nError == 0;
}

// Reads the position of the entry's source in the given time unit: the kept one, or a fresh one when the owner asks for it.
// 0x0000000140D5C0E0
bool sub_0000000140D5C0E0(Owner_140D593E0* pOwner, EntryRef_140D5C0E0* pRef, int* pPosition, int nTimeUnit)
{
    if (!pRef->pEntry || pRef->IsEmpty())
        return false;
    Source_140D5C0E0* pSource = pRef->GetSource();
    if (!pSource)
        return false;
    return ReadPosition(pOwner, pRef, pSource, pPosition, nTimeUnit);
}
