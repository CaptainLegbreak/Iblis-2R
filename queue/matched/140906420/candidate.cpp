// iblis: std:c++17
// appends a copy of an element, which may be one of the vector's own
#include <new>
struct IMemory_140906420
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Item_140906420
{
    int a00[3];                             // 0x00
};

struct Vector_140906420
{
    Item_140906420* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_140906420& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        return !nBytes ? nullptr : reinterpret_cast<IMemory_140906420*>((IMemory_140906420**)&g_0000000141C1DCD0)->Allocate(nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_140906420* p, Item_140906420* pEnd, Item_140906420* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140906420(*p);
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140906420* const pNew = static_cast<Item_140906420*>(Allocate(nNew * sizeof(Item_140906420), 1));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned && pData)
            {
                void* const pMemory = pData;
                reinterpret_cast<IMemory_140906420*>((IMemory_140906420**)&g_0000000141C1DCD0)->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Item_140906420& tValue);
};

// 0x0000000140906420
void Vector_140906420::PushBack(const Item_140906420& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_140906420* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Item_140906420(pData[nIndex]);
    else
        new (pTo) Item_140906420(tValue);
    ++nSize;
}
