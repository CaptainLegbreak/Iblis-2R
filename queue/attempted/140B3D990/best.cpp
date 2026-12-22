// iblis: std:c++17
#include <new>
// Grows the entry and chain arrays of a chained hash map (16-byte key, 24-byte value) to at least
// nCapacity (minimum 8), moving each entry into the new storage and destroying the old one.
struct Allocator_B2FFD0{virtual void Slot0();virtual void*Alloc(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};

typedef void* (*Fn_140B3D990)(void* pContext, void* pMemory, unsigned long long nSize, unsigned long long nAlign, bool bFlag, const char* szFile, int nLine);

struct Hooks_140B3D990
{
    char _pad00[0x08];
    Fn_140B3D990 pfnAlloc;                  // 0x08
    void* pContext;                         // 0x10
};
Hooks_140B3D990* sub_0000000140B2F0D0();   // 0x0000000140B2F0D0

struct Key_140B3D990
{
    unsigned long long nLow;                // 0x00
    unsigned long long nHigh;               // 0x08
};

template<class T> inline T Exchange_140B3D990(T& tValue, T tNew)
{
    T tOld = tValue;
    tValue = tNew;
    return tOld;
}

struct Value_140B3D990
{
    unsigned int nCount;                    // 0x00
    void* pData;                            // 0x08
    unsigned long long nCapacity;           // 0x10

    Value_140B3D990(Value_140B3D990&& tOther)
    {
        nCount = 0;
        pData = nullptr;
        nCapacity = 0;
        nCount = Exchange_140B3D990(tOther.nCount, 0u);
        pData = Exchange_140B3D990(tOther.pData, (void*)nullptr);
        nCapacity = Exchange_140B3D990(tOther.nCapacity, 0ull);
    }
    ~Value_140B3D990()
    {
        void* p = pData;
        Hooks_140B3D990* pHooks = sub_0000000140B2F0D0();
        if (p)
            pHooks->pfnAlloc(pHooks->pContext, p, 0, 0, true, 0, 0);
    }
};

struct Entry_140B3D990
{
    Key_140B3D990 tKey;                     // 0x00
    Value_140B3D990 tValue;                 // 0x10

    Entry_140B3D990(Entry_140B3D990&& tOther) : tKey(tOther.tKey), tValue(static_cast<Value_140B3D990&&>(tOther.tValue)) {}
};

struct Table_B2FFD0
{
    unsigned int* pBuckets;                 // 0x00
    Entry_140B3D990* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10
    Allocator_B2FFD0* pAllocator;           // 0x18
    unsigned int nBucketCount;              // 0x20
    unsigned int nCount;                    // 0x24
    unsigned int nEntryCapacity;            // 0x28
};
void sub_0000000140B2FFD0(Table_B2FFD0* p, unsigned int required);   // 0x0000000140B2FFD0


// 0x0000000140B3D990
void sub_0000000140B3D990(Table_B2FFD0* p, unsigned int nCapacity)
{
    if (!p->pBuckets)
        sub_0000000140B2FFD0(p, p->nBucketCount);
    unsigned int nNew = nCapacity >= 8 ? nCapacity : 8;
    Entry_140B3D990* pEntries = (Entry_140B3D990*)p->pAllocator->Alloc((unsigned long long)nNew * sizeof(Entry_140B3D990), 16);
    unsigned int* pNext = (unsigned int*)p->pAllocator->Alloc((unsigned long long)nNew * 4, 16);
    for (unsigned int i = 0; i < p->nCount; ++i)
    {
        new (&pEntries[i]) Entry_140B3D990(static_cast<Entry_140B3D990&&>(p->pEntries[i]));
        p->pEntries[i].~Entry_140B3D990();
        pNext[i] = p->pNext[i];
    }
    p->pAllocator->Free(p->pEntries);
    p->pAllocator->Free(p->pNext);
    p->pEntries = pEntries;
    p->pNext = pNext;
    p->nEntryCapacity = nNew;
}
