// iblis: std:c++17
// appends a copy of an element, which may be one of the vector's own
#include <new>
struct IMemory_140928F30
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_140928F30* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Count_140928F30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void DeleteThis();
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C
};
extern "C" long _InterlockedExchangeAdd(volatile long*, long);
#pragma intrinsic(_InterlockedExchangeAdd)
struct Weak_140928F30
{
    void* pObject;                          // 0x00
    Count_140928F30* pCount;                        // 0x08

    __forceinline Weak_140928F30(const Weak_140928F30& t) : pObject(t.pObject), pCount(t.pCount)
    {
        if (pCount)
            _InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&pCount->nWeaks), 1);
    }
    __forceinline Weak_140928F30(Weak_140928F30&& t) : pObject(t.pObject), pCount(t.pCount) { t.pCount = nullptr; }
    __forceinline ~Weak_140928F30()
    {
        Count_140928F30* const p = pCount;
        if (p && _InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&p->nWeaks), -1) == 1)
            p->DeleteThis();
    }
};
struct Four_140928F30
{
    void* a[5];
};
struct Item_140928F30
{
    Weak_140928F30 tOwner;                          // 0x00
    int n10;                                // 0x10
    bool b14;                               // 0x14
    bool b15;                               // 0x15
    Four_140928F30 t18;                             // 0x18
};

struct Vector_140928F30
{
    Item_140928F30* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_140928F30& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Item_140928F30* p, Item_140928F30* pEnd, Item_140928F30* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140928F30(static_cast<Item_140928F30&&>(*p));
    }
    static __forceinline void DestroyRange(Item_140928F30* p, Item_140928F30* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_140928F30();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140928F30* const pNew = static_cast<Item_140928F30*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Item_140928F30), 16));
            MoveRange(pData, pData + nSize, pNew);
            DestroyRange(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Item_140928F30& tValue);
};

// 0x0000000140928F30
void Vector_140928F30::PushBack(const Item_140928F30& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_140928F30* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Item_140928F30(pData[nIndex]);
    else
        new (pTo) Item_140928F30(tValue);
    ++nSize;
}
