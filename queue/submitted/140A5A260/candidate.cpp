// adds an empty element at the end
#include <new>
struct IMemory_140A5A260
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_140A5A260* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Item_140A5A260
{
    void* p00;
    void* p08;
    void* p10;
    void* p18;

    __forceinline Item_140A5A260() { p18 = nullptr; p00 = nullptr; p08 = nullptr; p10 = nullptr; }
    Item_140A5A260(const Item_140A5A260&) = default;
};

struct Vector_140A5A260
{
    Item_140A5A260* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void MoveRange(Item_140A5A260* const& pBegin, Item_140A5A260* const pEnd, Item_140A5A260* pTo)
    {
        Item_140A5A260* p = pBegin;
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140A5A260(*p);
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + (nCapacity >> 1);
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140A5A260* const pNew = static_cast<Item_140A5A260*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Item_140A5A260), 16));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Item_140A5A260* Add();
};

// 0x0000000140A5A260
Item_140A5A260* Vector_140A5A260::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_140A5A260* pAt = pData + nSize;
    Item_140A5A260*& pTo = pAt;
    new (pTo) Item_140A5A260();
    ++nSize;
    return pTo;
}
