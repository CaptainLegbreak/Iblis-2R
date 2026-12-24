// adds an empty element at the end
#include <new>
struct IMemory_1409E7570
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1409E7570* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Item_1409E7570
{
    void* p00;
    void* p08;
    void* p10;
    void* p18;

    __forceinline Item_1409E7570() { p18 = nullptr; p00 = nullptr; p08 = nullptr; p10 = nullptr; }
    Item_1409E7570(const Item_1409E7570&) = default;
};

struct Vector_1409E7570
{
    Item_1409E7570* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void MoveRange(Item_1409E7570* const& pBegin, Item_1409E7570* const pEnd, Item_1409E7570* pTo)
    {
        Item_1409E7570* p = pBegin;
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1409E7570(*p);
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + (nCapacity >> 1);
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1409E7570* const pNew = static_cast<Item_1409E7570*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Item_1409E7570), 16));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Item_1409E7570* Add();
};

// 0x00000001409E7570
Item_1409E7570* Vector_1409E7570::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1409E7570* pAt = pData + nSize;
    Item_1409E7570*& pTo = pAt;
    new (pTo) Item_1409E7570();
    ++nSize;
    return pTo;
}
