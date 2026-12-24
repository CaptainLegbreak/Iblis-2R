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

struct SharedPtr_1408B0A70
{
    void* pObject;                          // 0x00
    RefCount_140236970* pRep;               // 0x08

    SharedPtr_1408B0A70(SharedPtr_1408B0A70&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    ~SharedPtr_1408B0A70()
    {
        if (RefCount_140236970* p = pRep)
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

struct Entry_1408B0A70
{
    int nKey;                               // 0x00
    SharedPtr_1408B0A70 tValue;                     // 0x08

    Entry_1408B0A70(Entry_1408B0A70&&) = default;
};

struct Vector_00000001408B0A70
{
    Entry_1408B0A70* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the vector to hold at least nRequired elements: copies them into a new block, then destroys the old ones.
// 0x00000001408B0A70
void Vector_00000001408B0A70::Reserve(unsigned long long nRequired)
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
        Entry_1408B0A70* pNew = (Entry_1408B0A70*)pfnAllocate(pAllocator, nNew * sizeof(Entry_1408B0A70), 16);
        Entry_1408B0A70* pOut = pNew;
        Entry_1408B0A70* pEnd = pData + nSize;
        for (Entry_1408B0A70* p = pData; p != pEnd; ++p, ++pOut)
            new (pOut) Entry_1408B0A70(static_cast<Entry_1408B0A70&&>(*p));
        pEnd = pData + nSize;
        for (Entry_1408B0A70* p = pData; p != pEnd; ++p)
            p->~Entry_1408B0A70();
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
