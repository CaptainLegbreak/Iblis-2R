// Near miss for 0x14078C970 (95032: 0x1407FDA90), 2r-l32k: all 396 bytes' instructions in the original's order, but other registers
// (this in rdi for rsi, the key in esi for ebx, the zero in ebx for edi, the invalid index in r10d and edx for ecx and eax).
// Every address below is build 95032's; map them before use.
// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

unsigned int sub_00000001407E73C0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407E73C0
extern int g_0000000141D38140;   // 0x0000000141D38140

// A key and the index of its item; an empty slot has the invalid index.
struct Entry_1407FDA90
{
    unsigned int nKey;                      // 0x00
    unsigned int nIndex;                    // 0x04
};
extern Entry_1407FDA90 g_0000000141D38288;   // 0x0000000141D38288

struct Ref_1407FDDC0
{
    virtual void Slot0();
    virtual void Destroy();
    long nRefs;                             // 0x08
};
struct ItemRef_1407FDA90
{
    Ref_1407FDDC0* pShared;                 // 0x00

    __forceinline void Clear()
    {
        Ref_1407FDDC0* const p = pShared;
        if (p)
        {
            pShared = nullptr;
            if (_InterlockedExchangeAdd(&p->nRefs, -1) == 1)
                p->Destroy();
        }
    }
};
struct Array_1407FDDC0
{
    ItemRef_1407FDA90* pData;               // 0x00
    int nSize;                              // 0x08
    int nCapacity;                          // 0x0C

    void Erase(unsigned int nFirst, unsigned int nLast);   // 0x00000001407FDDC0
};

__forceinline unsigned int Hash_1407FDA90(unsigned int nKey) { return sub_00000001407E73C0(&nKey, 4, 4); }

struct Slots_1407FDA90
{
    Entry_1407FDA90* pSlots;                // 0x00
    unsigned int nCapacity;                 // 0x08
    unsigned int nUsed;                     // 0x0C

    // The index of the key's item, and its slot.
    __forceinline unsigned int Find(unsigned int nKey, unsigned int& nFound) const
    {
        if (nCapacity == 0)
            return g_0000000141D38140;
        const unsigned int nMask = nCapacity - 1;
        unsigned int nSlot = Hash_1407FDA90(nKey) & nMask;
        unsigned int nProbe = 0;
        while (pSlots[nSlot].nKey != nKey)
        {
            if (pSlots[nSlot].nIndex == (unsigned int)g_0000000141D38140 && pSlots[nSlot].nKey != g_0000000141D38288.nKey)
                return g_0000000141D38140;
            ++nProbe;
            nSlot = (nSlot + nProbe) & nMask;
        }
        nFound = nSlot;
        return pSlots[nSlot].nIndex;
    }
    __forceinline unsigned int FirstUsed() const
    {
        for (unsigned int i = 0; i < nCapacity; ++i)
        {
            if (pSlots[i].nIndex != (unsigned int)g_0000000141D38140)
                return i;
        }
        return g_0000000141D38140;
    }

    // Walks the slots in use.
    struct Iterator
    {
        Entry_1407FDA90* p;
        Entry_1407FDA90* pEnd;

        __forceinline Iterator(Entry_1407FDA90* pAt, Entry_1407FDA90* pLast) : p(pAt), pEnd(pLast) {}
        __forceinline Iterator(const Slots_1407FDA90* t, unsigned int i)
        {
            p = t->pSlots;
            pEnd = p + t->nCapacity;
            p += i == (unsigned int)g_0000000141D38140 ? t->nCapacity : i;
        }
        __forceinline void Next()
        {
            do
                ++p;
            while (p < pEnd && p->nIndex == (unsigned int)g_0000000141D38140);
        }
    };
    __forceinline Iterator Begin() const
    {
        return Iterator(this, FirstUsed());
    }
    __forceinline static Iterator Make(Entry_1407FDA90* p, unsigned int i, unsigned int n)
    {
        i = i == (unsigned int)g_0000000141D38140 ? n : i;
        return Iterator(p + i, p + n);
    }
};

struct Object_1407FDA90
{
    char a00[0x10];
    unsigned int nKey;                      // 0x10
};

struct Map_1407FDA90
{
    char a00[0x18];                         // 0x00
    Array_1407FDDC0 tItems;                 // 0x18
    Slots_1407FDA90 tSlots;                 // 0x28
    char a38[0x18];                         // 0x38
    unsigned char bKeepPlaces : 1;          // 0x50

    bool Remove(const Object_1407FDA90* pObject);
};

// Removes the item with an object's key: its place stays empty, or the later items move up and their slots follow.
// 0x00000001407FDA90
bool Map_1407FDA90::Remove(const Object_1407FDA90* pObject)
{
    unsigned int nSlot;
    const unsigned int nItem = tSlots.Find(pObject->nKey, nSlot);
    if (nItem == (unsigned int)g_0000000141D38140 || nSlot == (unsigned int)g_0000000141D38140)
        return false;
    const bool bKeep = bKeepPlaces;
    if (bKeep)
        tItems.pData[nItem].Clear();
    else
        tItems.Erase(nItem, nItem + 1);
    tSlots.pSlots[nSlot] = g_0000000141D38288;
    --tSlots.nUsed;
    if (nItem != (unsigned int)g_0000000141D38140 && !bKeep)
    {
        for (Slots_1407FDA90::Iterator t = tSlots.Begin(); t.p != t.pEnd; t.Next())
        {
            const unsigned int n = t.p->nIndex;
            if (n != (unsigned int)g_0000000141D38140 && n > nItem)
                t.p->nIndex = n - 1;
        }
    }
    return true;
}
