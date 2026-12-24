// iblis: std:c++17
// adds a pointer to the list kept for the whole program, when there is one to add
#include <new>
struct IMemory_14057B9E0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_14057B9E0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Item_14057B9E0
{
    void* p00;                              // 0x00
};

struct Vector_14057B9E0
{
    Item_14057B9E0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_14057B9E0& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Item_14057B9E0* p, Item_14057B9E0* pEnd, Item_14057B9E0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_14057B9E0(static_cast<Item_14057B9E0&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_14057B9E0* const pNew = static_cast<Item_14057B9E0*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Item_14057B9E0), 16));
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
    __forceinline void PushBack(const Item_14057B9E0& tValue);
};

__forceinline void Vector_14057B9E0::PushBack(const Item_14057B9E0& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_14057B9E0* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Item_14057B9E0(pData[nIndex]);
    else
        new (pTo) Item_14057B9E0(tValue);
    ++nSize;
}

extern Vector_14057B9E0 g_00000001419563F0;   // 0x00000001419563F0

// 0x000000014057B9E0
void AddItemUnlessNull(void* pItem)
{
    if (!pItem)
        return;
    g_00000001419563F0.PushBack(reinterpret_cast<const Item_14057B9E0&>(pItem));
}
