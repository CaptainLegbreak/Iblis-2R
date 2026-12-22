// iblis: std:c++17
// adds a held object to the owner's list together with its weight
#include <new>
struct IMemory_1408871D0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1408871D0
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1408871D0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1408871D0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

extern "C" long _InterlockedExchangeAdd(volatile long*, long);
#pragma intrinsic(_InterlockedExchangeAdd)
struct Object_1408871D0
{
    volatile long nUses;                    // 0x00
};
void sub_000000014084CCB0(Object_1408871D0* p);   // 0x000000014084CCB0
// iblis: differs the same function, seen through the types this unit names
struct Ref_1408871D0
{
    Object_1408871D0* p;                            // 0x00

    __forceinline Ref_1408871D0() : p(nullptr) {}
    __forceinline Ref_1408871D0(Ref_1408871D0&& t) : p(t.p) { t.p = nullptr; }
    __forceinline Ref_1408871D0& operator=(const Ref_1408871D0& t)
    {
        Object_1408871D0* const pNew = t.p;
        if (pNew != p)
        {
            if (p)
                sub_000000014084CCB0(p);
            p = pNew;
            if (p)
                _InterlockedExchangeAdd(&p->nUses, 1);
        }
        return *this;
    }
    __forceinline ~Ref_1408871D0() { if (p) sub_000000014084CCB0(p); }
};
struct Item_1408871D0
{
    Ref_1408871D0 tObject;                          // 0x00
    float fWeight;                          // 0x08

    Item_1408871D0() = default;
    __forceinline Item_1408871D0(Item_1408871D0&& t) : tObject(static_cast<Ref_1408871D0&&>(t.tObject)), fWeight(t.fWeight) {}
};

struct Vector_1408871D0
{
    Item_1408871D0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1408871D0* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_1408871D0*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1408871D0**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_1408871D0* p, Item_1408871D0* pEnd, Item_1408871D0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1408871D0(static_cast<Item_1408871D0&&>(*p));
    }
    static __forceinline void DestroyRange(Item_1408871D0* p, Item_1408871D0* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_1408871D0();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1408871D0* const pNew = static_cast<Item_1408871D0*>(Allocate(nNew * sizeof(Item_1408871D0), 16));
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
    __forceinline Item_1408871D0& Add();
};

__forceinline Item_1408871D0& Vector_1408871D0::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1408871D0* const pTo = pData + nSize;
    new (pTo) Item_1408871D0();
    ++nSize;
    return *pTo;
}

struct Owner_1408871D0
{
    char a00[0x126810];                     // 0x000000
    Vector_1408871D0 tList;                               // 0x126810

    void Add(Ref_1408871D0 tObject, float fWeight);
};

// 0x00000001408871D0
void Owner_1408871D0::Add(Ref_1408871D0 tObject, float fWeight)
{
    Item_1408871D0& t = tList.Add();
    t.tObject = tObject;
    t.fWeight = fWeight;
}
