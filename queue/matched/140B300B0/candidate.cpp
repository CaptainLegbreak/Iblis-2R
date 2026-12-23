extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Allocator_B2FFD0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

#include <new>
inline unsigned int Max(const unsigned int& a, const unsigned int& b)
{
    return a < b ? b : a;
}

struct Counted_140B300B0
{
    virtual void Slot0();
    virtual void Destroy();
    volatile long nRefs;                    // 0x08
};

struct Ref_140B300B0
{
    Counted_140B300B0* pObject;

    Ref_140B300B0(Ref_140B300B0&& tOther) : pObject(tOther.pObject) { tOther.pObject = nullptr; }
    ~Ref_140B300B0()
    {
        Counted_140B300B0* const p = pObject;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->Destroy();
    }
};

// A link in a ring.
struct Link_140B300B0
{
    Link_140B300B0* pNext;                  // 0x00
    Link_140B300B0* pPrevious;              // 0x08

    Link_140B300B0(Link_140B300B0&& tOther)
    {
        pPrevious = tOther.pPrevious;
        pNext = tOther.pNext;
        pPrevious->pNext = this;
        pNext->pPrevious = this;
        tOther.pPrevious = &tOther;
        tOther.pNext = &tOther;
    }
    ~Link_140B300B0()
    {
        pPrevious->pNext = pNext;
        pNext->pPrevious = pPrevious;
        pPrevious = this;
        pNext = this;
    }
};

struct Key_140B300B0
{
    unsigned int a[4];
};

struct Entry_B2FFD0
{
    Key_140B300B0 tKey;                     // 0x00
    Ref_140B300B0 tRef;                     // 0x10
    Link_140B300B0 tLink;                   // 0x18
};

struct Table_B2FFD0
{
    unsigned int* pBuckets;                 // 0x00
    Entry_B2FFD0* pEntries;                 // 0x08
    unsigned int* pNext;                    // 0x10
    Allocator_B2FFD0* pAllocator;           // 0x18
    unsigned int nBucketCount;                  // 0x20
    unsigned int nCount;                    // 0x24
    unsigned int nEntryCapacity;            // 0x28
};

void sub_0000000140B2FFD0(Table_B2FFD0* pTable, unsigned int nRequired);   // 0x0000000140B2FFD0

// Makes room for at least 8 entries: moves the entries and their next links to new memory.
// 0x0000000140B300B0
void sub_0000000140B300B0(Table_B2FFD0* pTable, unsigned int nRequired)
{
    if (!pTable->pBuckets)
        sub_0000000140B2FFD0(pTable, pTable->nBucketCount);
    const unsigned int nCapacity = Max(nRequired, 8);
    Entry_B2FFD0* const pEntries = (Entry_B2FFD0*)pTable->pAllocator->Alloc(sizeof(Entry_B2FFD0) * (unsigned long long)nCapacity, 16);
    unsigned int* const pNext = (unsigned int*)pTable->pAllocator->Alloc(sizeof(unsigned int) * (unsigned long long)nCapacity, 16);
    for (unsigned int i = 0; i < pTable->nCount; ++i)
    {
        new (&pEntries[i]) Entry_B2FFD0((Entry_B2FFD0&&)pTable->pEntries[i]);
        pTable->pEntries[i].~Entry_B2FFD0();
        pNext[i] = pTable->pNext[i];
    }
    pTable->pAllocator->Free(pTable->pEntries);
    pTable->pAllocator->Free(pTable->pNext);
    pTable->pEntries = pEntries;
    pTable->pNext = pNext;
    pTable->nEntryCapacity = nCapacity;
}
