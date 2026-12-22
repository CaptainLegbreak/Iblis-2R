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

// A weak pointer.
struct Entry_1406E8080
{
    void* pObject;                          // 0x00
    RefCount_14027D6D0* pRep;               // 0x08

    Entry_1406E8080(Entry_1406E8080&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep) { tOther.pRep = nullptr; }
    ~Entry_1406E8080()
    {
        if (RefCount_14027D6D0* p = pRep)
        {
            if (p->nWeaks.fetch_sub(1, std::memory_order_acq_rel) == 1)
                p->DeleteThis();
        }
    }
};

struct Vector_1406E8080
{
    Entry_1406E8080* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Entry_1406E8080& operator[](unsigned long long n) { return pData[n]; }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Entry_1406E8080* pNew = (Entry_1406E8080*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1406E8080), 0x10);
            Entry_1406E8080* pOut = pNew;
            Entry_1406E8080* pEnd = pData + nSize;
            for (Entry_1406E8080* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_1406E8080(static_cast<Entry_1406E8080&&>(*p));
            pEnd = pData + nSize;
            for (Entry_1406E8080* p = pData; p != pEnd; ++p)
                p->~Entry_1406E8080();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(Entry_1406E8080&& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x00000001406E8080
void Vector_1406E8080::PushBack(Entry_1406E8080&& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_1406E8080* pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Entry_1406E8080(static_cast<Entry_1406E8080&&>((*this)[nIndex]));
    else
        new (pTo) Entry_1406E8080(static_cast<Entry_1406E8080&&>(tValue));
    ++nSize;
}
