// iblis: std:c++17
// adds an element at the end and gives it back
#include <new>
struct IMemory_140537E50
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140537E50
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140537E50* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140537E50* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Shared_140537E50
{
    void* pObject;                          // 0x00
    void* pCount;                           // 0x08

    __forceinline Shared_140537E50() : pObject(nullptr), pCount(nullptr) {}
    __forceinline Shared_140537E50(Shared_140537E50&& t) : pObject(t.pObject), pCount(t.pCount) { t.pObject = nullptr; t.pCount = nullptr; }
};
struct Triple_140537E50
{
    float x;
    float y;
    float z;
};
struct Item_140537E50
{
    Shared_140537E50 tOwner;                        // 0x00
    Triple_140537E50 tFrom;                         // 0x10
    Triple_140537E50 tTo;                           // 0x1C
};
void sub_00000001401B1C30(Item_140537E50* pFirst, Item_140537E50* pLast);   // 0x00000001401B1C30
// iblis: differs the same function, seen through the types this unit names

struct Vector_140537E50
{
    Item_140537E50* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140537E50* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_140537E50*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140537E50**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_140537E50* p, Item_140537E50* pEnd, Item_140537E50* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140537E50(static_cast<Item_140537E50&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140537E50* const pNew = static_cast<Item_140537E50*>(Allocate(nNew * sizeof(Item_140537E50), 16));
            MoveRange(pData, pData + nSize, pNew);
            sub_00000001401B1C30(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Item_140537E50* Add();
};

// 0x0000000140537E50
Item_140537E50* Vector_140537E50::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_140537E50* const pTo = pData + nSize;
    new (pTo) Item_140537E50();
    ++nSize;
    return pTo;
}
