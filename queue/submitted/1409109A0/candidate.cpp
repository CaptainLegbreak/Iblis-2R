// iblis: std:c++17
// adds a source to the mix with its share, and takes that much from the others
#include <new>
struct IMemory_1409109A0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1409109A0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Count_1409109A0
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
struct Shared_1409109A0
{
    void* pObject;                          // 0x00
    Count_1409109A0* pCount;                        // 0x08

    __forceinline Shared_1409109A0() : pObject(nullptr), pCount(nullptr) {}
    __forceinline Shared_1409109A0(Shared_1409109A0&& t) : pObject(t.pObject), pCount(t.pCount) { t.pObject = nullptr; t.pCount = nullptr; }
    Shared_1409109A0& operator=(const Shared_1409109A0& tOther);   // 0x00000001401ADFB0
    __forceinline ~Shared_1409109A0()
    {
        struct W_p_0 { Count_1409109A0* v; }; W_p_0 w_p; w_p.v = pCount; Count_1409109A0*& p = w_p.v;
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
struct Item_1409109A0
{
    Shared_1409109A0 tSource;                       // 0x00
    bool bFixed;                            // 0x10
    float fShare;                           // 0x14
    float fRest;                            // 0x18
};
struct View_1409109A0
{
    Shared_1409109A0 tSource;                       // 0x00
    bool bFixed;                            // 0x10
    float fShare;                           // 0x14
    float fRest;                            // 0x18
};
void sub_000000014053CBF0(Item_1409109A0* pFirst, Item_1409109A0* pLast);   // 0x000000014053CBF0
// iblis: differs the same function, seen through the types this unit names

struct Vector_1409109A0
{
    Item_1409109A0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void MoveRange(Item_1409109A0* p, Item_1409109A0* pEnd, Item_1409109A0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1409109A0(static_cast<Item_1409109A0&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1409109A0* const pNew = static_cast<Item_1409109A0*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Item_1409109A0), 16));
            MoveRange(pData, pData + nSize, pNew);
            sub_000000014053CBF0(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline Item_1409109A0& Add();
};

__forceinline Item_1409109A0& Vector_1409109A0::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1409109A0* const pTo = pData + nSize;
    new (pTo) Item_1409109A0();
    ++nSize;
    return *pTo;
}

static __forceinline const float& Clamp(const float& f, const float& fLow, const float& fHigh) { return f < fLow ? fLow : fHigh < f ? fHigh : f; }

// 0x00000001409109A0
void AddSource(Vector_1409109A0& tMix, Shared_1409109A0 tSource, float fWeight, bool bFixed)
{
    if (!tSource.pObject)
        return;
    const float fShare = Clamp(fWeight, 0.0f, 1.0f);
    const float fKeep = 1.0f - fShare;
    for (Item_1409109A0 *q = tMix.pData, *pEnd = tMix.pData + tMix.nSize; q != pEnd; ++q)
    {
        View_1409109A0* const p = reinterpret_cast<View_1409109A0*>(q);
        p->fShare = fKeep * p->fShare;
        if (!bFixed)
            p->fRest = fKeep * p->fRest;
    }
    View_1409109A0& t = reinterpret_cast<View_1409109A0&>(tMix.Add());
    t.tSource = tSource;
    t.fShare = fShare;
    t.bFixed = bFixed;
    t.fRest = bFixed ? 0.0f : fShare;
}
