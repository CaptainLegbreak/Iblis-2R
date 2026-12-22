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
struct Entry_140D5F5A0
{
    void* pObject;                          // 0x00
    RefCount_14027D6D0* pRep;               // 0x08

    Entry_140D5F5A0(const Entry_140D5F5A0& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep)
            pRep->nWeaks.fetch_add(1);
    }
    Entry_140D5F5A0(Entry_140D5F5A0&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep) { tOther.pRep = nullptr; }
    ~Entry_140D5F5A0()
    {
        if (RefCount_14027D6D0* p = pRep)
        {
            if (p->nWeaks.fetch_sub(1, std::memory_order_acq_rel) == 1)
                p->DeleteThis();
        }
    }
};

struct Vector_140D5F5A0
{
    Entry_140D5F5A0* pData;                         // 0x00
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
            Entry_140D5F5A0* pNew = (Entry_140D5F5A0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_140D5F5A0), 0x10);
            Entry_140D5F5A0* pOut = pNew;
            Entry_140D5F5A0* pEnd = pData + nSize;
            for (Entry_140D5F5A0* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140D5F5A0(static_cast<Entry_140D5F5A0&&>(*p));
            pEnd = pData + nSize;
            for (Entry_140D5F5A0* p = pData; p != pEnd; ++p)
                p->~Entry_140D5F5A0();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Entry_140D5F5A0& EmplaceBack(const Entry_140D5F5A0& tValue);   // 0x0000000140D5F5A0
};

// A node watched through the entries: its control block and the object it stands for.
struct Node_140D5DD70
{
    void* pUnknown00;                       // 0x00
    RefCount_14027D6D0* pRep;               // 0x08
    struct Target_140D5DD70* pTarget;       // 0x10

    bool Expired() const { return pRep ? pRep->nUses.load() == 0 : true; }
};

struct Target_140D5DD70
{
    char unk0x00[0x70];
    char tSecond[0xA4 - 0x70];              // 0x70
    unsigned int nFlagsA4;                  // 0xA4
    unsigned int nFlagsA8;                  // 0xA8
};

struct Watcher_140D5DD70
{
    char unk0x00[0x18];
    Vector_140D5F5A0 tEntries;              // 0x18
};

void sub_00000001401ADFB0(void* pThis, void* pSource);   // 0x00000001401ADFB0
struct Context_140D5DD70;
bool sub_0000000140D593E0(Context_140D5DD70* pThis, Entry_140D5F5A0* pEntry, int nFlags);   // 0x0000000140D593E0

// Hooks the entry's live node up to the watcher: the watcher keeps a weak copy of the entry, the node's target gets
// bit 16 in both flag words and the source copied in, then the context takes the entry; false when anything is missing.
// 0x0000000140D5DD70
bool sub_0000000140D5DD70(Context_140D5DD70* pThis, Entry_140D5F5A0* pEntry, Watcher_140D5DD70** ppWatcher)
{
    Node_140D5DD70* pNode = (Node_140D5DD70*)pEntry->pObject;
    if (!pNode)
        return false;
    if (pNode->Expired())
        return false;
    Target_140D5DD70* pTarget = ((Node_140D5DD70*)pEntry->pObject)->pTarget;
    if (!pTarget)
        return false;
    Watcher_140D5DD70* pWatcher = *ppWatcher;
    if (!pWatcher || !*(void**)pWatcher)
        return false;
    ((Watcher_140D5DD70*)*(void**)pWatcher)->tEntries.EmplaceBack(*pEntry);
    pTarget->nFlagsA4 |= 0x10000;
    pTarget->nFlagsA8 |= 0x10000;
    sub_00000001401ADFB0(pTarget->tSecond, ppWatcher);
    return sub_0000000140D593E0(pThis, pEntry, 0);
}
