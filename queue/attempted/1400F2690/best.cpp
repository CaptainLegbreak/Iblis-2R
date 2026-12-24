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

// The game's shared pointer.
struct Shared_1400F2690
{
    void* pObject;                          // 0x00
    RefCount_140236970* pRep;               // 0x08

    Shared_1400F2690() : pObject(nullptr), pRep(nullptr) {}
    Shared_1400F2690(Shared_1400F2690&& o) : pObject(nullptr), pRep(nullptr) { Swap(o); }
    __forceinline void Swap(Shared_1400F2690& o)
    {
        void* p = o.pObject;
        RefCount_140236970* q = o.pRep;
        o.pObject = pObject;
        o.pRep = pRep;
        pObject = p;
        pRep = q;
    }
    ~Shared_1400F2690()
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

struct Inner_1400F2690
{
    Shared_1400F2690 t00;                           // 0x00
    int n10;                                // 0x10

    Inner_1400F2690() : n10(0) {}
    Inner_1400F2690(Inner_1400F2690&& o) : t00(static_cast<Shared_1400F2690&&>(o.t00)), n10(o.n10) {}
};
struct Entry_1400F2690
{
    Inner_1400F2690 t00;                            // 0x00
    int n14;                                // 0x14

    Entry_1400F2690() : n14(0) {}
    Entry_1400F2690(Entry_1400F2690&& o) : t00(static_cast<Inner_1400F2690&&>(o.t00)), n14(o.n14) {}
};

struct Vector_1400F2690
{
    Entry_1400F2690* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

};

extern Vector_1400F2690 g_00000001418F7610;   // 0x00000001418F7610

// Appends an empty element to the global array and returns it.
// 0x00000001400F2690
Entry_1400F2690& sub_00000001400F2690()
{
    Vector_1400F2690& tVector = g_00000001418F7610;
    if (g_00000001418F7610.nSize == g_00000001418F7610.nCapacity)
    {
        unsigned long long nRequired = g_00000001418F7610.nCapacity + 1;
        if (nRequired > g_00000001418F7610.nCapacity)
        {
            unsigned long long nNew = g_00000001418F7610.nCapacity + g_00000001418F7610.nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            g_00000001418F7610.nCapacity = nNew;
            Entry_1400F2690* pNew = (Entry_1400F2690*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_1400F2690), 0x10);
            Entry_1400F2690* pOut = pNew;
            Entry_1400F2690* pEnd = tVector.pData + g_00000001418F7610.nSize;
            for (Entry_1400F2690* p = tVector.pData; p != pEnd; ++p, ++pOut)
                new (pOut) Entry_1400F2690(static_cast<Entry_1400F2690&&>(*p));
            pEnd = tVector.pData + g_00000001418F7610.nSize;
            for (Entry_1400F2690* p = tVector.pData; p != pEnd; ++p)
                p->~Entry_1400F2690();
            if (!tVector.bNotOwned)
            {
                void* pMemory = tVector.pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            tVector.pData = pNew;
            tVector.bNotOwned = 0;
        }
    }
    Entry_1400F2690* pTo = tVector.pData + g_00000001418F7610.nSize;
    new (pTo) Entry_1400F2690();
    ++g_00000001418F7610.nSize;
    return *pTo;
}
