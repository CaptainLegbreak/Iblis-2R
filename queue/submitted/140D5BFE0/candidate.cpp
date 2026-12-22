#include <intrin.h>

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
struct Data_140D5BFE0
{
    char pad0[8];
    Atomic<long> nCount;                    // 0x08
};

struct ResourceVtbl_140D5BFE0
{
    void* apSlots00[24];
    int (*pfnGetLength)(struct Resource_140D5BFE0* pResource, unsigned int* pLength, int nUnit);   // 0xC0
};

struct Resource_140D5BFE0
{
    ResourceVtbl_140D5BFE0* pVtbl;                // 0x00
    char pad08[0x1C0 - 0x08];
    int nState;                             // 0x1C0

    bool IsReady() const { return nState == 0 || nState == 7; }
};

struct Holder_140D5BFE0
{
    char pad00[0x10];
    Resource_140D5BFE0* pResource;                // 0x10
};

struct Source_140D5BFE0
{
    char pad00[0x10];
    int nUnit;                              // 0x10
    unsigned int nPosition;                 // 0x14
    char pad18[0xA4 - 0x18];
    unsigned int nSet;                      // 0xA4
    unsigned int nChanged;                  // 0xA8
};

struct Entry_140D5BFE0
{
    char pad0[8];
    Data_140D5BFE0* pData;                        // 0x08
    Source_140D5BFE0* pSource;                    // 0x10
    char pad18[8];
    Holder_140D5BFE0* pHolder;                    // 0x20
};

// A reference to an entry.
struct EntryRef_140D5BFE0
{
    Entry_140D5BFE0* pEntry;

    bool IsEmpty() const { return pEntry->pData ? pEntry->pData->nCount == 0 : true; }
    Source_140D5BFE0* GetSource() const { return pEntry->pSource; }
};

struct Owner_140D593E0;
struct EntryRef_140D593E0;
bool sub_0000000140D593E0(Owner_140D593E0* pOwner, EntryRef_140D593E0* pRef, int nMode);   // 0x0000000140D593E0
int sub_0000000140D59830(void* pUnused, int nTimeUnit);   // 0x0000000140D59830

// Sets the position of the entry's source, in the given time unit, when it lies within the length of its resource.
// 0x0000000140D5BFE0
bool sub_0000000140D5BFE0(Owner_140D593E0* pOwner, EntryRef_140D5BFE0* pRef, unsigned int nPosition, int nTimeUnit)
{
    if (!pRef->pEntry || pRef->IsEmpty())
        return false;
    Source_140D5BFE0* pSource = pRef->GetSource();
    if (!pSource || !pRef->pEntry->pHolder)
        return false;
    Resource_140D5BFE0* pResource = pRef->pEntry->pHolder->pResource;
    if (!pResource)
        return false;
    const int nUnit = sub_0000000140D59830(pOwner, nTimeUnit);
    unsigned int nLength = 0;
    if (!pResource->IsReady())
        return false;
    auto pfnGetLength = pResource->pVtbl->pfnGetLength;
    if (pfnGetLength(pResource, &nLength, nUnit) != 0 || nPosition > nLength)
        return false;
    __iso_volatile_store32((volatile int*)&pSource->nPosition, nPosition);
    __iso_volatile_store32((volatile int*)&pSource->nUnit, nUnit);
    pSource->nSet |= 0x200;
    pSource->nChanged |= 0x200;
    return sub_0000000140D593E0(pOwner, (EntryRef_140D593E0*)pRef, 0);
}
