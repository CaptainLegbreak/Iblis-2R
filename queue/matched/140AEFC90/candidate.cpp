// iblis: std:c++17
#include <atomic>
#include <new>

struct Allocator_140AEFF00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Control_140AB4300
{
    virtual void Slot0();
    virtual void Destroy();
    std::atomic<unsigned> nRefs;        // 0x08
};

struct Key_140AEFC90
{
    void* pFirst;
    void* pSecond;
};

// An entry of the map: a 16-byte key and a counted reference.
struct Entry_140AEFC90
{
    Key_140AEFC90 tKey;                 // 0x00
    Control_140AB4300* pControl;        // 0x10

    Entry_140AEFC90(Entry_140AEFC90&& other) : tKey(other.tKey), pControl(other.pControl) { other.pControl = nullptr; }
    ~Entry_140AEFC90()
    {
        Control_140AB4300* pOld = pControl;
        if (pOld && pOld->nRefs.fetch_sub(1) == 1)
            pOld->Destroy();
    }
};

struct Index_140AEFF00
{
    unsigned int* pBuckets;             // 0x00
    Entry_140AEFC90* pEntries;          // 0x08
    unsigned int* pNext;                // 0x10
    Allocator_140AEFF00* pAllocator;    // 0x18
    unsigned int nBuckets;              // 0x20
    unsigned int nCount;                // 0x24
    unsigned int nCapacity;             // 0x28
};
void sub_0000000140AEFF00(Index_140AEFF00* pThis, unsigned int nBuckets);   // 0x0000000140AEFF00

// Makes room for one more entry in the given bucket's chain (doubling the entries when they are full, at least 8) and
// returns its place, which the caller constructs.
// 0x0000000140AEFC90
Entry_140AEFC90* sub_0000000140AEFC90(Index_140AEFF00* pThis, unsigned int nBucket)
{
    unsigned int nIndex = pThis->nCount;
    if (nIndex == pThis->nCapacity)
    {
        unsigned int nCapacity = pThis->nCapacity * 2;
        if (!pThis->pBuckets)
            sub_0000000140AEFF00(pThis, pThis->nBuckets);
        if (nCapacity < 8)
            nCapacity = 8;
        auto pEntries = static_cast<Entry_140AEFC90*>(pThis->pAllocator->Alloc((unsigned long long)nCapacity * sizeof(Entry_140AEFC90), 16));
        auto pNext = static_cast<unsigned int*>(pThis->pAllocator->Alloc((unsigned long long)nCapacity * sizeof(unsigned int), 16));
        for (unsigned int i = 0; i < pThis->nCount; ++i)
        {
            new (pEntries + i) Entry_140AEFC90(static_cast<Entry_140AEFC90&&>(pThis->pEntries[i]));
            pThis->pEntries[i].~Entry_140AEFC90();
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
