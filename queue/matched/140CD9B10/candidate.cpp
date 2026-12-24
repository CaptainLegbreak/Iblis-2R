// iblis: std:c++17
#include <atomic>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// The game's shared pointer control block: atomic use and weak counts, then destroy and delete.
struct RefCount_140236970
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    std::atomic<long> nUses;                // 0x08
    std::atomic<long> nWeaks;               // 0x0C
};

// A weak pointer.
struct Entry_140CDB340
{
    void* pObject;                          // 0x00
    RefCount_140236970* pRep;               // 0x08

    Entry_140CDB340(const Entry_140CDB340& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep)
            pRep->nWeaks.fetch_add(1);
    }
    Entry_140CDB340(Entry_140CDB340&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep) { tOther.pRep = nullptr; }
    ~Entry_140CDB340()
    {
        if (RefCount_140236970* p = pRep)
        {
            if (p->nWeaks.fetch_sub(1, std::memory_order_acq_rel) == 1)
                p->DeleteThis();
        }
    }
};

struct Vector_140CDB340
{
    Entry_140CDB340* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Entry_140CDB340* pNew = (Entry_140CDB340*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_140CDB340), 0x10);
            Entry_140CDB340* pOut = pNew;
            Entry_140CDB340* pEnd = pData + nSize;
            for (Entry_140CDB340* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140CDB340(static_cast<Entry_140CDB340&&>(*p));
            pEnd = pData + nSize;
            for (Entry_140CDB340* p = pData; p != pEnd; ++p)
                p->~Entry_140CDB340();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Entry_140CDB340& EmplaceBack(const Entry_140CDB340& tValue);   // 0x0000000140CDB340
};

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
struct Data_140CD9B10
{
    char pad0[8];
    Atomic<long> nCount;                    // 0x08
};

// A shared reference: the object and its control block.
struct Handle_14089E520
{
    void* pObject;                          // 0x00
    void* pControl;                         // 0x08

    Handle_14089E520& operator=(const Handle_14089E520& tOther);   // 0x0000000140170660
};

struct Source_140CD9B10
{
    char pad00[0x70];
    Handle_14089E520 tWatcher;              // 0x70
    char pad80[0xA4 - 0x80];
    unsigned int nSet;                      // 0xA4
    unsigned int nChanged;                  // 0xA8
};

struct Entry_140CD9B10
{
    char pad0[8];
    Data_140CD9B10* pData;                        // 0x08
    Source_140CD9B10* pSource;                    // 0x10
};

// A reference to an entry.
struct EntryRef_140CD9B10
{
    Entry_140CD9B10* pEntry;

    bool IsEmpty() const { return pEntry->pData ? pEntry->pData->nCount == 0 : true; }
    Source_140CD9B10* GetSource() const { return pEntry->pSource; }
};

struct Watcher_140CD9B10
{
    char pad00[0x18];
    Vector_140CDB340 tEntries;              // 0x18
};

// A shared reference to a watcher's own block.
struct WatcherRef_140CD9B10
{
    Watcher_140CD9B10** ppWatcher;
};

struct Context_140CD9B10;
struct EntryRef_140CD5180;
struct Owner_140CD5180;
bool sub_0000000140CD5180(Owner_140CD5180* pThis, EntryRef_140CD5180* pEntry, int nFlags);   // 0x0000000140CD5180

// Adds the entry to a watcher's list, keeps the watcher on the entry's source, marks it as set and changed, then has the
// owner apply it.
// 0x0000000140CD9B10
bool sub_0000000140CD9B10(Context_140CD9B10* pOwner, EntryRef_140CD9B10* pRef, WatcherRef_140CD9B10* pWatcher)
{
    if (!pRef->pEntry || pRef->IsEmpty())
        return false;
    Source_140CD9B10* pSource = pRef->GetSource();
    if (!pSource)
        return false;
    if (!pWatcher->ppWatcher || !*pWatcher->ppWatcher)
        return false;
    (*pWatcher->ppWatcher)->tEntries.EmplaceBack(*(Entry_140CDB340*)pRef);
    pSource->nSet |= 0x10000;
    pSource->nChanged |= 0x10000;
    pSource->tWatcher = *(const Handle_14089E520*)pWatcher;
    return sub_0000000140CD5180((Owner_140CD5180*)pOwner, (EntryRef_140CD5180*)((Entry_140CDB340*)pRef), 0);
}
