// iblis: std:c++17
// adds an element at the end and gives it back
#include <new>
struct IMemory_1404C76D0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1404C76D0
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1404C76D0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1404C76D0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Shared_1404C76D0
{
    void* pObject;                          // 0x00
    void* pCount;                           // 0x08

    __forceinline Shared_1404C76D0() : pObject(nullptr), pCount(nullptr) {}
    __forceinline Shared_1404C76D0(Shared_1404C76D0&& t) : pObject(t.pObject), pCount(t.pCount) { t.pObject = nullptr; t.pCount = nullptr; }
};
struct Triple_1404C76D0
{
    float x;
    float y;
    float z;
};
struct One { float v; };
struct OneI { int v; };
struct TripleI { int x, y, z; };
struct Item_1404C76D0
{
    Shared_1404C76D0 tOwner;                        // 0x00
    Triple_1404C76D0 tFrom;                         // 0x10
    int tA; int tB;
};
void sub_00000001401742E0(Item_1404C76D0* pFirst, Item_1404C76D0* pLast);   // 0x00000001401742E0
// iblis: differs the same function, seen through the types this unit names

struct Vector_1404C76D0
{
    Item_1404C76D0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1404C76D0* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_1404C76D0*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1404C76D0**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_1404C76D0* p, Item_1404C76D0* pEnd, Item_1404C76D0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1404C76D0(static_cast<Item_1404C76D0&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1404C76D0* const pNew = static_cast<Item_1404C76D0*>(Allocate(nNew * sizeof(Item_1404C76D0), 16));
            MoveRange(pData, pData + nSize, pNew);
            sub_00000001401742E0(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Item_1404C76D0* Add();
};

// 0x00000001404C76D0
Item_1404C76D0* Vector_1404C76D0::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1404C76D0* const pTo = pData + nSize;
    new (pTo) Item_1404C76D0();
    ++nSize;
    return pTo;
}
