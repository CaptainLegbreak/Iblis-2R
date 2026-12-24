// (standard)
#include <new>
// Grows the entry and chain arrays of a chained hash map (16-byte key, 24-byte value) to at least
// nCapacity (minimum 8), moving each entry into the new storage and destroying the old one.
struct Allocator_B2FFD0{virtual void Slot0();virtual void*Alloc(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};

typedef void* (*Fn_140AC39D0)(void* pContext, void* pMemory, unsigned long long nSize, unsigned long long nAlign, bool bFlag, const char* szFile, int nLine);

struct Hooks_140AC6E00
{
    char _pad00[0x08];
    Fn_140AC39D0 pfnAlloc;                  // 0x08
    void* pContext;                         // 0x10
};
Hooks_140AC6E00* sub_0000000140AB60C0();   // 0x0000000140AB60C0

struct Key_140AC39D0
{
    unsigned long long nLow;                // 0x00
    unsigned long long nHigh;               // 0x08
};

template<class T> inline T Exchange_140AC39D0(T& tValue, T tNew)
{
    T tOld = tValue;
    tValue = tNew;
    return tOld;
}

struct Value_140AC39D0
{
    unsigned int nCount;                    // 0x00
    void* pData;                            // 0x08
    unsigned long long nCapacity;           // 0x10

    Value_140AC39D0(Value_140AC39D0&& tOther)
    {
        nCount = 0;
        pData = nullptr;
        nCapacity = 0;
        nCount = Exchange_140AC39D0(tOther.nCount, 0u);
        pData = Exchange_140AC39D0(tOther.pData, (void*)nullptr);
        nCapacity = Exchange_140AC39D0(tOther.nCapacity, 0ull);
    }
    ~Value_140AC39D0()
    {
        void* p = pData;
        Hooks_140AC6E00* pHooks = sub_0000000140AB60C0();
        if (p)
            pHooks->pfnAlloc(pHooks->pContext, p, 0, 0, true, 0, 0);
    }
};

struct Entry_140AC39D0
{
    Key_140AC39D0 tKey;                     // 0x00
    Value_140AC39D0 tValue;                 // 0x10

    Entry_140AC39D0(Entry_140AC39D0&& tOther) : tKey(tOther.tKey), tValue(static_cast<Value_140AC39D0&&>(tOther.tValue)) {}
};

struct Table_B2FFD0
{
    unsigned int* pBuckets;                 // 0x00
    Entry_140AC39D0* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10
    Allocator_B2FFD0* pAllocator;           // 0x18
    unsigned int nBucketCount;              // 0x20
    unsigned int nCount;                    // 0x24
    unsigned int nEntryCapacity;            // 0x28
};
void sub_0000000140AB5D70(Table_B2FFD0* p, unsigned int required);   // 0x0000000140AB5D70


// 0x0000000140AC39D0
void sub_0000000140AC39D0(Table_B2FFD0* p, unsigned int nCapacity)
{
    if (!p->pBuckets)
        sub_0000000140AB5D70(p, p->nBucketCount);
    unsigned int nNew = nCapacity >= 8 ? nCapacity : 8;
    Entry_140AC39D0* pEntries = (Entry_140AC39D0*)p->pAllocator->Alloc((unsigned long long)nNew * sizeof(Entry_140AC39D0), 16);
    unsigned int* pNext = (unsigned int*)p->pAllocator->Alloc((unsigned long long)nNew * 4, 16);
    for (unsigned int i = 0; i < p->nCount; ++i)
    {
        new (&pEntries[i]) Entry_140AC39D0(static_cast<Entry_140AC39D0&&>(p->pEntries[i]));
        p->pEntries[i].~Entry_140AC39D0();
        pNext[i] = p->pNext[i];
    }
    p->pAllocator->Free(p->pEntries);
    p->pAllocator->Free(p->pNext);
    p->pEntries = pEntries;
    p->pNext = pNext;
    p->nEntryCapacity = nNew;
}
