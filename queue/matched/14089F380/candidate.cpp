// iblis: std:c++17
// adds a source to the mix with its share, and takes that much from the others
#include <new>
struct IMemory_14089F380
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_14089F380* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Count_14089F380
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C
};
extern "C" long _InterlockedExchangeAdd(volatile long*, long);
#pragma intrinsic(_InterlockedExchangeAdd)
struct Shared_14089F380
{
    void* pObject;                          // 0x00
    Count_14089F380* pCount;                        // 0x08

    __forceinline Shared_14089F380() : pObject(nullptr), pCount(nullptr) {}
    __forceinline Shared_14089F380(Shared_14089F380&& t) : pObject(t.pObject), pCount(t.pCount) { t.pObject = nullptr; t.pCount = nullptr; }
    Shared_14089F380& operator=(const Shared_14089F380& tOther);   // 0x0000000140170660
    __forceinline ~Shared_14089F380()
    {
        struct W_p_0 { Count_14089F380* v; }; W_p_0 w_p; w_p.v = pCount; Count_14089F380*& p = w_p.v;
        if (p && _InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&p->nUses), -1) == 1)
        {
            p->Destroy();
            long nLeft = _InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&p->nWeaks), -1);
            nLeft -= 1;
            if (!nLeft)
                p->DeleteThis();
        }
    }
};
struct Item_14089F380
{
    Shared_14089F380 tSource;                       // 0x00
    bool bFixed;                            // 0x10
    float fShare;                           // 0x14
    float fRest;                            // 0x18
};
struct View_14089F380
{
    Shared_14089F380 tSource;                       // 0x00
    bool bFixed;                            // 0x10
    float fShare;                           // 0x14
    float fRest;                            // 0x18
};
void sub_00000001404CE350(Item_14089F380* pFirst, Item_14089F380* pLast);   // 0x00000001404CE350
// iblis: differs the same function, seen through the types this unit names

struct Vector_14089F380
{
    Item_14089F380* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void MoveRange(Item_14089F380* p, Item_14089F380* pEnd, Item_14089F380* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_14089F380(static_cast<Item_14089F380&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_14089F380* const pNew = static_cast<Item_14089F380*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Item_14089F380), 16));
            MoveRange(pData, pData + nSize, pNew);
            sub_00000001404CE350(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline Item_14089F380& Add();
};

__forceinline Item_14089F380& Vector_14089F380::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_14089F380* const pTo = pData + nSize;
    new (pTo) Item_14089F380();
    ++nSize;
    return *pTo;
}

static __forceinline const float& Clamp(const float& f, const float& fLow, const float& fHigh) { return f < fLow ? fLow : fHigh < f ? fHigh : f; }

// 0x000000014089F380
void AddSource(Vector_14089F380& tMix, Shared_14089F380 tSource, float fWeight, bool bFixed)
{
    if (!tSource.pObject)
        return;
    const float fShare = Clamp(fWeight, 0.0f, 1.0f);
    const float fKeep = 1.0f - fShare;
    for (Item_14089F380 *q = tMix.pData, *pEnd = tMix.pData + tMix.nSize; q != pEnd; ++q)
    {
        View_14089F380* const p = reinterpret_cast<View_14089F380*>(q);
        p->fShare = fKeep * p->fShare;
        if (!bFixed)
            p->fRest = fKeep * p->fRest;
    }
    View_14089F380& t = reinterpret_cast<View_14089F380&>(tMix.Add());
    t.tSource = tSource;
    t.fShare = fShare;
    t.bFixed = bFixed;
    t.fRest = bFixed ? 0.0f : fShare;
}
