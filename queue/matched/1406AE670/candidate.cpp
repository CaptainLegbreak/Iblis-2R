// iblis: std:c++17
// appends an element by moving it in; it may be one of the array's own
#include <new>
struct IMemory_1406AE670
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1406AE670* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Pool_1406AE670
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
// iblis: differs the same global, seen through the types this unit names
struct Block_1406AE670
{
    void* pMemory;                          // 0x00

    __forceinline Block_1406AE670(Block_1406AE670&& t) : pMemory(t.Release()) {}
    __forceinline void* Release() { void* const p = pMemory; pMemory = nullptr; return p; }
    __forceinline ~Block_1406AE670()
    {
        if (pMemory)
            reinterpret_cast<Pool_1406AE670*>((Pool_1406AE670**)g_0000000141A87F18)->Free(pMemory);
    }
};
struct Part1_1406AE670
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08

    __forceinline Part1_1406AE670(Part1_1406AE670&& t) : p00(t.p00), p08(t.p08) {}
};
struct Item_1406AE670
{
    Part1_1406AE670 t00;                            // 0x00
    Block_1406AE670 tBlock;                         // 0x10
    bool b18;                               // 0x18
};

struct Vector_1406AE670
{
    Item_1406AE670* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_1406AE670& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Item_1406AE670* p, Item_1406AE670* pEnd, Item_1406AE670* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1406AE670(static_cast<Item_1406AE670&&>(*p));
    }
    static __forceinline void DestroyRange(Item_1406AE670* p, Item_1406AE670* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_1406AE670();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1406AE670* const pNew = static_cast<Item_1406AE670*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Item_1406AE670), 16));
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
    void PushBack(Item_1406AE670&& tValue);
};

// 0x00000001406AE670
void Vector_1406AE670::PushBack(Item_1406AE670&& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1406AE670* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Item_1406AE670(static_cast<Item_1406AE670&&>((*this)[nIndex]));
    else
        new (pTo) Item_1406AE670(static_cast<Item_1406AE670&&>(tValue));
    ++nSize;
}
