#include <atomic>
#include <cstring>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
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

struct WeakPtr_14060EAC0
{
    void* pObject;                          // 0x00
    RefCount_14027D6D0* pRep;               // 0x08

    WeakPtr_14060EAC0(WeakPtr_14060EAC0&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep) { tOther.pRep = nullptr; }
    ~WeakPtr_14060EAC0()
    {
        if (RefCount_14027D6D0* p = pRep)
        {
            if (p->nWeaks.fetch_sub(1, std::memory_order_acq_rel) == 1)
                p->DeleteThis();
        }
    }
};
struct Point_14060EAC0
{
    float fX;                               // 0x00
    float fY;                               // 0x04
};

struct Entry_14060EAC0
{
    WeakPtr_14060EAC0 tOwner;                       // 0x00
    unsigned long long n10;                 // 0x10
    unsigned long long n18;                 // 0x18
    Point_14060EAC0 t20;                            // 0x20
    int n28;                                // 0x28
    bool b2C;                               // 0x2C

    Entry_14060EAC0(Entry_14060EAC0&&) = default;
};

struct Vector_000000014060EAC0
{
    Entry_14060EAC0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the vector to hold at least nRequired elements: copies them into a new block, then destroys the old ones.
// 0x000000014060EAC0
void Vector_000000014060EAC0::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Entry_14060EAC0* pNew = (Entry_14060EAC0*)pfnAllocate(pAllocator, nNew * sizeof(Entry_14060EAC0), 16);
        Entry_14060EAC0* pOut = pNew;
        Entry_14060EAC0* pEnd = pData + nSize;
        for (Entry_14060EAC0* p = pData; p != pEnd; ++p, ++pOut)
            new (pOut) Entry_14060EAC0(static_cast<Entry_14060EAC0&&>(*p));
        pEnd = pData + nSize;
        for (Entry_14060EAC0* p = pData; p != pEnd; ++p)
            p->~Entry_14060EAC0();
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
