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

struct SharedPtr_140922060
{
    void* pObject;                          // 0x00
    RefCount_14027D6D0* pRep;               // 0x08

    SharedPtr_140922060(SharedPtr_140922060&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    ~SharedPtr_140922060()
    {
        if (RefCount_14027D6D0* p = pRep)
        {
            if (p->nUses.fetch_sub(1, std::memory_order_acq_rel) == 1)
            {
                p->Destroy();
                if (p->nWeaks.fetch_sub(1, std::memory_order_acq_rel) == 1)
                    p->DeleteThis();
            }
        }
    }
};

struct Entry_140922060
{
    int nKey;                               // 0x00
    SharedPtr_140922060 tValue;                     // 0x08

    Entry_140922060(Entry_140922060&&) = default;
};

struct Vector_0000000140922060
{
    Entry_140922060* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the vector to hold at least nRequired elements: copies them into a new block, then destroys the old ones.
// 0x0000000140922060
void Vector_0000000140922060::Reserve(unsigned long long nRequired)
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
        Entry_140922060* pNew = (Entry_140922060*)pfnAllocate(pAllocator, nNew * sizeof(Entry_140922060), 16);
        Entry_140922060* pOut = pNew;
        Entry_140922060* pEnd = pData + nSize;
        for (Entry_140922060* p = pData; p != pEnd; ++p, ++pOut)
            new (pOut) Entry_140922060(static_cast<Entry_140922060&&>(*p));
        pEnd = pData + nSize;
        for (Entry_140922060* p = pData; p != pEnd; ++p)
            p->~Entry_140922060();
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
