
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
struct Data_140D5BBC0
{
    char pad0[8];
    Atomic<long> nCount;                    // 0x08
};

struct Source_140D5BBC0
{
    void* pHandle;                          // 0x00
    char pad08[0xA0 - 0x8];
    bool bFlag;                             // 0xA0
};

struct Entry_140D5BBC0
{
    char pad0[8];
    Data_140D5BBC0* pData;                        // 0x08
    Source_140D5BBC0* pSource;                    // 0x10
};

// A reference to an entry.
struct EntryRef_140D5BBC0
{
    Entry_140D5BBC0* pEntry;

    bool IsEmpty() const { return pEntry->pData ? pEntry->pData->nCount == 0 : true; }
    Source_140D5BBC0* GetSource() const { return pEntry->pSource; }
};

// Marks the source of a live entry that has a handle.
// 0x0000000140D5BBC0
bool sub_0000000140D5BBC0(void* pOwner, EntryRef_140D5BBC0* pRef)
{
    if (!pRef->pEntry || pRef->IsEmpty())
        return false;
    Source_140D5BBC0* pSource = pRef->GetSource();
    if (!pSource || !pSource->pHandle)
        return false;
    pSource->bFlag = true;
    return true;
}
