extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// std::atomic as the compiler sees it: a plain access and a barrier the compiler may not move memory accesses across.
template<class T> struct Atomic
{
    T tValue;

    __forceinline operator T() const
    {
        _ReadWriteBarrier();
        const T t = *(volatile const T*)&tValue;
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
struct Data_140CD79B0
{
    char pad0[8];
    Atomic<long> nCount;                    // 0x08
};

struct Source_140CD79B0
{
    void* pObject;                          // 0x00
    char pad08[0xA0 - 0x08];
    bool bDirty;                            // 0xA0
};

struct Entry_140CD79B0
{
    char pad0[8];
    Data_140CD79B0* pData;                        // 0x08
    Source_140CD79B0* pSource;                    // 0x10
};

// A reference to an entry.
struct EntryRef_140CD79B0
{
    Entry_140CD79B0* pEntry;

    bool IsEmpty() const { return pEntry->pData ? pEntry->pData->nCount == 0 : true; }
    Source_140CD79B0* GetSource() const { return pEntry->pSource; }
};

struct Owner_140CD5180;
struct EntryRef_140CD5180;
bool sub_0000000140CD5180(Owner_140CD5180* pOwner, EntryRef_140CD5180* pRef, int nMode);   // 0x0000000140CD5180

// Clears the mark on the entry's source and has the owner apply it.
// 0x0000000140CD79B0
bool sub_0000000140CD79B0(Owner_140CD5180* pOwner, EntryRef_140CD79B0* pRef)
{
    if (!pRef->pEntry || pRef->IsEmpty())
        return false;
    Source_140CD79B0* pSource = pRef->GetSource();
    if (!pSource || !pSource->pObject)
        return false;
    pSource->bDirty = false;
    return sub_0000000140CD5180(pOwner, (EntryRef_140CD5180*)pRef, 0);
}
