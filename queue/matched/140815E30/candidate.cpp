// iblis: std:c++17
// adds a held object to the owner's list together with its weight
#include <new>
struct IMemory_140815E30
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140815E30
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140815E30* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140815E30* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

extern "C" long _InterlockedExchangeAdd(volatile long*, long);
#pragma intrinsic(_InterlockedExchangeAdd)
struct Object_140815E30
{
    volatile long nUses;                    // 0x00
};
void sub_00000001407DBB70(Object_140815E30* p);   // 0x00000001407DBB70
// iblis: differs the same function, seen through the types this unit names
struct Ref_140815E30
{
    Object_140815E30* p;                            // 0x00

    __forceinline Ref_140815E30() : p(nullptr) {}
    __forceinline Ref_140815E30(Ref_140815E30&& t) : p(t.p) { t.p = nullptr; }
    __forceinline Ref_140815E30& operator=(const Ref_140815E30& t)
    {
        Object_140815E30* const pNew = t.p;
        if (pNew != p)
        {
            if (p)
                sub_00000001407DBB70(p);
            p = pNew;
            if (p)
                _InterlockedExchangeAdd(&p->nUses, 1);
        }
        return *this;
    }
    __forceinline ~Ref_140815E30() { if (p) sub_00000001407DBB70(p); }
};
struct Item_140815E30
{
    Ref_140815E30 tObject;                          // 0x00
    float fWeight;                          // 0x08

    Item_140815E30() = default;
    __forceinline Item_140815E30(Item_140815E30&& t) : tObject(static_cast<Ref_140815E30&&>(t.tObject)), fWeight(t.fWeight) {}
};

struct Vector_140815E30
{
    Item_140815E30* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140815E30* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_140815E30*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140815E30**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_140815E30* p, Item_140815E30* pEnd, Item_140815E30* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140815E30(static_cast<Item_140815E30&&>(*p));
    }
    static __forceinline void DestroyRange(Item_140815E30* p, Item_140815E30* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_140815E30();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140815E30* const pNew = static_cast<Item_140815E30*>(Allocate(nNew * sizeof(Item_140815E30), 16));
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
    __forceinline Item_140815E30& Add();
};

__forceinline Item_140815E30& Vector_140815E30::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_140815E30* const pTo = pData + nSize;
    new (pTo) Item_140815E30();
    ++nSize;
    return *pTo;
}

struct Owner_140815E30
{
    char a00[0x126800];                     // 0x000000
    Vector_140815E30 tList;                               // 0x126810

    void Add(Ref_140815E30 tObject, float fWeight);
};

// 0x0000000140815E30
void Owner_140815E30::Add(Ref_140815E30 tObject, float fWeight)
{
    Item_140815E30& t = tList.Add();
    t.tObject = tObject;
    t.fWeight = fWeight;
}
