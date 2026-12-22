// iblis: std:c++17
#include <atomic>
#include <new>

struct Allocator_140B69E70
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Control_140B2E2E0
{
    virtual void Slot0();
    virtual void Destroy();
    std::atomic<unsigned> nRefs;        // 0x08
};

struct Key_140B69C00
{
    void* pFirst;
    void* pSecond;
};

// An entry of the map: a 16-byte key and a counted reference.
struct Entry_140B69C00
{
    Key_140B69C00 tKey;                 // 0x00
    Control_140B2E2E0* pControl;        // 0x10

    Entry_140B69C00(Entry_140B69C00&& other) : tKey(other.tKey), pControl(other.pControl) { other.pControl = nullptr; }
    ~Entry_140B69C00()
    {
        Control_140B2E2E0* pOld = pControl;
        if (pOld && pOld->nRefs.fetch_sub(1) == 1)
            pOld->Destroy();
    }
};

struct Index_140B69E70
{
    unsigned int* pBuckets;             // 0x00
    Entry_140B69C00* pEntries;          // 0x08
    unsigned int* pNext;                // 0x10
    Allocator_140B69E70* pAllocator;    // 0x18
    unsigned int nBuckets;              // 0x20
    unsigned int nCount;                // 0x24
    unsigned int nCapacity;             // 0x28
};
void sub_0000000140B69E70(Index_140B69E70* pThis, unsigned int nBuckets);   // 0x0000000140B69E70

// Makes room for one more entry in the given bucket's chain (doubling the entries when they are full, at least 8) and
// returns its place, which the caller constructs.
// 0x0000000140B69C00
Entry_140B69C00* sub_0000000140B69C00(Index_140B69E70* pThis, unsigned int nBucket)
{
    unsigned int nIndex = pThis->nCount;
    if (nIndex == pThis->nCapacity)
    {
        unsigned int nCapacity = pThis->nCapacity * 2;
        if (!pThis->pBuckets)
            sub_0000000140B69E70(pThis, pThis->nBuckets);
        if (nCapacity < 8)
            nCapacity = 8;
        auto pEntries = static_cast<Entry_140B69C00*>(pThis->pAllocator->Alloc((unsigned long long)nCapacity * sizeof(Entry_140B69C00), 16));
        auto pNext = static_cast<unsigned int*>(pThis->pAllocator->Alloc((unsigned long long)nCapacity * sizeof(unsigned int), 16));
        for (unsigned int i = 0; i < pThis->nCount; ++i)
        {
            new (pEntries + i) Entry_140B69C00(static_cast<Entry_140B69C00&&>(pThis->pEntries[i]));
            pThis->pEntries[i].~Entry_140B69C00();
            pNext[i] = pThis->pNext[i];
        }
        pThis->pAllocator->Free(pThis->pEntries);
        pThis->pAllocator->Free(pThis->pNext);
        pThis->pEntries = pEntries;
        pThis->nCapacity = nCapacity;
        pThis->pNext = pNext;
    }
    pThis->pNext[nIndex] = pThis->pBuckets[nBucket];
    pThis->pBuckets[nBucket] = nIndex;
    ++pThis->nCount;
    return pThis->pEntries + nIndex;
}
