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
    Entry_140CDB340& EmplaceBack(const Entry_140CDB340& tValue);
};

// Appends an element and returns it.
// 0x0000000140CDB340
Entry_140CDB340& Vector_140CDB340::EmplaceBack(const Entry_140CDB340& tValue)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_140CDB340* pTo = pData + nSize;
    new (pTo) Entry_140CDB340(tValue);
    ++nSize;
    return *pTo;
}
