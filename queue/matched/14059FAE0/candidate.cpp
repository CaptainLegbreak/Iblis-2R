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

struct WeakPtr_14059FAE0
{
    void* pObject;                          // 0x00
    RefCount_140236970* pRep;               // 0x08

    WeakPtr_14059FAE0(WeakPtr_14059FAE0&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep) { tOther.pRep = nullptr; }
    ~WeakPtr_14059FAE0()
    {
        if (RefCount_140236970* p = pRep)
        {
            if (p->nWeaks.fetch_sub(1, std::memory_order_acq_rel) == 1)
                p->DeleteThis();
        }
    }
};
struct Point_14059FAE0
{
    float fX;                               // 0x00
    float fY;                               // 0x04
};

struct Entry_14059FAE0
{
    WeakPtr_14059FAE0 tOwner;                       // 0x00
    unsigned long long n10;                 // 0x10
    unsigned long long n18;                 // 0x18
    Point_14059FAE0 t20;                            // 0x20
    int n28;                                // 0x28
    bool b2C;                               // 0x2C

    Entry_14059FAE0(Entry_14059FAE0&&) = default;
};

struct Vector_000000014059FAE0
{
    Entry_14059FAE0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the vector to hold at least nRequired elements: copies them into a new block, then destroys the old ones.
// 0x000000014059FAE0
void Vector_000000014059FAE0::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Entry_14059FAE0* pNew = (Entry_14059FAE0*)pfnAllocate(pAllocator, nNew * sizeof(Entry_14059FAE0), 16);
        Entry_14059FAE0* pOut = pNew;
        Entry_14059FAE0* pEnd = pData + nSize;
        for (Entry_14059FAE0* p = pData; p != pEnd; ++p, ++pOut)
            new (pOut) Entry_14059FAE0(static_cast<Entry_14059FAE0&&>(*p));
        pEnd = pData + nSize;
        for (Entry_14059FAE0* p = pData; p != pEnd; ++p)
            p->~Entry_14059FAE0();
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
