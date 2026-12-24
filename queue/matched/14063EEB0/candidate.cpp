// iblis: std:c++17
// appends an element by moving it in; it may be one of the array's own
#include <new>
struct IMemory_14063EEB0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_14063EEB0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Pool_14063EEB0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct Block_14063EEB0
{
    void* pMemory;                          // 0x00

    __forceinline Block_14063EEB0(Block_14063EEB0&& t) : pMemory(t.Release()) {}
    __forceinline void* Release() { void* const p = pMemory; pMemory = nullptr; return p; }
    __forceinline ~Block_14063EEB0()
    {
        if (pMemory)
            reinterpret_cast<Pool_14063EEB0*>((Pool_14063EEB0**)((char*)&g_0000000141998D18))->Free(pMemory);
    }
};
struct Part1_14063EEB0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08

    __forceinline Part1_14063EEB0(Part1_14063EEB0&& t) : p00(t.p00), p08(t.p08) {}
};
struct Item_14063EEB0
{
    Part1_14063EEB0 t00;                            // 0x00
    Block_14063EEB0 tBlock;                         // 0x10
    bool b18;                               // 0x18
};

struct Vector_14063EEB0
{
    Item_14063EEB0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_14063EEB0& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Item_14063EEB0* p, Item_14063EEB0* pEnd, Item_14063EEB0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_14063EEB0(static_cast<Item_14063EEB0&&>(*p));
    }
    static __forceinline void DestroyRange(Item_14063EEB0* p, Item_14063EEB0* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_14063EEB0();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_14063EEB0* const pNew = static_cast<Item_14063EEB0*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Item_14063EEB0), 16));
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
    void PushBack(Item_14063EEB0&& tValue);
};

// 0x000000014063EEB0
void Vector_14063EEB0::PushBack(Item_14063EEB0&& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_14063EEB0* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Item_14063EEB0(static_cast<Item_14063EEB0&&>((*this)[nIndex]));
    else
        new (pTo) Item_14063EEB0(static_cast<Item_14063EEB0&&>(tValue));
    ++nSize;
}
