// iblis: std:c++17
// appends a copy of an element, which may be one of the vector's own
#include <new>
struct IMemory_1408B7960
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1408B7960* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Count_1408B7960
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
struct Weak_1408B7960
{
    void* pObject;                          // 0x00
    Count_1408B7960* pCount;                        // 0x08

    __forceinline Weak_1408B7960(const Weak_1408B7960& t) : pObject(t.pObject), pCount(t.pCount)
    {
        if (pCount)
            _InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&pCount->nWeaks), 1);
    }
    __forceinline Weak_1408B7960(Weak_1408B7960&& t) : pObject(t.pObject), pCount(t.pCount) { t.pCount = nullptr; }
    __forceinline ~Weak_1408B7960()
    {
        Count_1408B7960* const p = pCount;
        if (p && _InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&p->nWeaks), -1) == 1)
            p->DeleteThis();
    }
};
struct Four_1408B7960
{
    void* a[5];
};
struct Item_1408B7960
{
    Weak_1408B7960 tOwner;                          // 0x00
    int n10;                                // 0x10
    bool b14;                               // 0x14
    bool b15;                               // 0x15
    Four_1408B7960 t18;                             // 0x18
};

struct Vector_1408B7960
{
    Item_1408B7960* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_1408B7960& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Item_1408B7960* p, Item_1408B7960* pEnd, Item_1408B7960* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1408B7960(static_cast<Item_1408B7960&&>(*p));
    }
    static __forceinline void DestroyRange(Item_1408B7960* p, Item_1408B7960* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_1408B7960();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1408B7960* const pNew = static_cast<Item_1408B7960*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Item_1408B7960), 16));
            MoveRange(pData, pData + nSize, pNew);
            DestroyRange(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Item_1408B7960& tValue);
};

// 0x00000001408B7960
void Vector_1408B7960::PushBack(const Item_1408B7960& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1408B7960* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Item_1408B7960(pData[nIndex]);
    else
        new (pTo) Item_1408B7960(tValue);
    ++nSize;
}
