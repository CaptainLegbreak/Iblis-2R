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

// The game's shared pointer.
struct Shared_140111A40
{
    void* pObject;                          // 0x00
    RefCount_14027D6D0* pRep;               // 0x08

    Shared_140111A40() : pObject(nullptr), pRep(nullptr) {}
    Shared_140111A40(Shared_140111A40&& o) : pObject(nullptr), pRep(nullptr) { Swap(o); }
    __forceinline void Swap(Shared_140111A40& o)
    {
        void* p = o.pObject;
        RefCount_14027D6D0* q = o.pRep;
        o.pObject = pObject;
        o.pRep = pRep;
        pObject = p;
        pRep = q;
    }
    ~Shared_140111A40()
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

struct Inner_140111A40
{
    Shared_140111A40 t00;                           // 0x00
    int n10;                                // 0x10

    Inner_140111A40() : n10(0) {}
    Inner_140111A40(Inner_140111A40&& o) : t00(static_cast<Shared_140111A40&&>(o.t00)), n10(o.n10) {}
};
struct Entry_140111A40
{
    Inner_140111A40 t00;                            // 0x00
    int n14;                                // 0x14

    Entry_140111A40() : n14(0) {}
    Entry_140111A40(Entry_140111A40&& o) : t00(static_cast<Inner_140111A40&&>(o.t00)), n14(o.n14) {}
};

struct Vector_140111A40
{
    Entry_140111A40* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

};

extern Vector_140111A40 g_00000001419E6620;   // 0x00000001419E6620

// Appends an empty element to the global array and returns it.
// 0x0000000140111A40
Entry_140111A40& sub_0000000140111A40()
{
    Vector_140111A40& tVector = g_00000001419E6620;
    if (g_00000001419E6620.nSize == g_00000001419E6620.nCapacity)
    {
        unsigned long long nRequired = g_00000001419E6620.nCapacity + 1;
        if (nRequired > g_00000001419E6620.nCapacity)
        {
            unsigned long long nNew = g_00000001419E6620.nCapacity + g_00000001419E6620.nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            g_00000001419E6620.nCapacity = nNew;
            Entry_140111A40* pNew = (Entry_140111A40*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_140111A40), 0x10);
            Entry_140111A40* pOut = pNew;
            Entry_140111A40* pEnd = tVector.pData + g_00000001419E6620.nSize;
            for (Entry_140111A40* p = tVector.pData; p != pEnd; ++p, ++pOut)
                new (pOut) Entry_140111A40(static_cast<Entry_140111A40&&>(*p));
            pEnd = tVector.pData + g_00000001419E6620.nSize;
            for (Entry_140111A40* p = tVector.pData; p != pEnd; ++p)
                p->~Entry_140111A40();
            if (!tVector.bNotOwned)
            {
                void* pMemory = tVector.pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            tVector.pData = pNew;
            tVector.bNotOwned = 0;
        }
    }
    Entry_140111A40* pTo = tVector.pData + g_00000001419E6620.nSize;
    new (pTo) Entry_140111A40();
    ++g_00000001419E6620.nSize;
    return *pTo;
}
