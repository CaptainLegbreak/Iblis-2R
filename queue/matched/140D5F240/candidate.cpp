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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// The game's shared pointer control block: atomic use and weak counts, then destroy and delete.
struct RefCount_14027D6D0
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    std::atomic<long> nUses;                // 0x08
    std::atomic<long> nWeaks;               // 0x0C
};

struct Weak_140D5F240
{
    void* pObject;                          // 0x00
    RefCount_14027D6D0* pRep;               // 0x08
};

// The game's shared pointer.
struct Shared_140D5F240
{
    void* pObject;                          // 0x00
    RefCount_14027D6D0* pRep;               // 0x08

    Shared_140D5F240() : pObject(nullptr), pRep(nullptr) {}
    Shared_140D5F240(Shared_140D5F240&& o) : pObject(o.pObject), pRep(o.pRep)
    {
        o.pObject = nullptr;
        o.pRep = nullptr;
    }
    Shared_140D5F240(const Weak_140D5F240& o) : pObject(o.pObject), pRep(o.pRep)
    {
        if (pRep && !AddUse(pRep))
            pObject = nullptr;
    }
    // Adds a use unless there are none left.
    static __forceinline bool AddUse(RefCount_14027D6D0* p)
    {
        long n = p->nUses.load();
        while (n != 0)
        {
            if (p->nUses.compare_exchange_weak(n, n + 1))
                return true;
        }
        return false;
    }
};

typedef Shared_140D5F240 Entry_140D5F240;
void sub_0000000140548190(Entry_140D5F240* pFirst, Entry_140D5F240* pLast);   // 0x0000000140548190
// iblis: differs the same object seen through this vector element

struct Vector_140D5F240
{
    Entry_140D5F240* pData;                         // 0x00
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
            Entry_140D5F240* pNew = (Entry_140D5F240*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_140D5F240), 0x10);
            Entry_140D5F240* pOut = pNew;
            Entry_140D5F240* pEnd = pData + nSize;
            for (Entry_140D5F240* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140D5F240(static_cast<Entry_140D5F240&&>(*p));
            sub_0000000140548190(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Entry_140D5F240& EmplaceBack(const Weak_140D5F240& tValue);
};

// Appends an element and returns it.
// 0x0000000140D5F240
Entry_140D5F240& Vector_140D5F240::EmplaceBack(const Weak_140D5F240& tValue)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_140D5F240* pTo = pData + nSize;
    new (pTo) Entry_140D5F240(tValue);
    ++nSize;
    return *pTo;
}
