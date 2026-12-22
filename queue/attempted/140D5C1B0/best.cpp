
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
struct Data_140D5C1B0
{
    char pad0[8];
    Atomic<long> nCount;                    // 0x08
};

struct Resource_140D5C1B0
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual int GetLength(unsigned int* pLength, int nUnit);   // 0xC0
    char pad08[0x1C0 - 0x08];
    int nState;                             // 0x1C0

    int ReadLength(unsigned int* pLength, int nUnit) { return nState == 0 || nState == 7 ? GetLength(pLength, nUnit) : 0x36; }
};

struct Holder_140D5C1B0
{
    char pad00[0x10];
    Resource_140D5C1B0* pResource;                // 0x10
};

struct Source_140D5C1B0
{
    void* pHandle;                          // 0x00
};

struct Entry_140D5C1B0
{
    char pad0[8];
    Data_140D5C1B0* pData;                        // 0x08
    Source_140D5C1B0* pSource;                    // 0x10
    char pad18[8];
    Holder_140D5C1B0* pHolder;                    // 0x20
};

// A reference to an entry.
struct EntryRef_140D5C1B0
{
    Entry_140D5C1B0* pEntry;

    bool IsEmpty() const { return pEntry->pData ? pEntry->pData->nCount == 0 : true; }
    Source_140D5C1B0* GetSource() const { return pEntry->pSource; }
};

struct Owner_140D593E0;
struct EntryRef_140D593E0;
bool sub_0000000140D593E0(Owner_140D593E0* pOwner, EntryRef_140D593E0* pRef, int nMode);   // 0x0000000140D593E0
int sub_0000000140D59830(void* pUnused, int nTimeUnit);   // 0x0000000140D59830

// Reads the length of the entry's resource in the given time unit.
// 0x0000000140D5C1B0
bool sub_0000000140D5C1B0(Owner_140D593E0* pOwner, EntryRef_140D5C1B0* pRef, unsigned int* pLength, int nTimeUnit)
{
    if (!pRef->pEntry || pRef->IsEmpty())
        return false;
    if (!pRef->GetSource())
        return false;
    Resource_140D5C1B0* pResource = pRef->pEntry->pHolder->pResource;
    if (!pResource)
        return false;
    const int nUnit = sub_0000000140D59830(nullptr, nTimeUnit);
    return pResource->ReadLength(pLength, nUnit) == 0;
}
