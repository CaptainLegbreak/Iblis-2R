// iblis: std:c++17
// sets the number of elements: drops the ones past it, or adds empty ones
#include <new>
struct IMemory_140896160
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Item_140896160
{
    void* p00 = nullptr;                    // 0x00
    void* p08 = nullptr;                    // 0x08
};
extern "C" void* memcpy(void* pTo, const void* pFrom, unsigned long long nSize);   // 0x00000001414E2EA0

struct Vector_140896160
{
    Item_140896160* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        return !nBytes ? nullptr : reinterpret_cast<IMemory_140896160*>((IMemory_140896160**)&g_0000000141C1DCD0)->Allocate(nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_140896160* p, Item_140896160* pEnd, Item_140896160* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140896160(*p);
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140896160* const pNew = static_cast<Item_140896160*>(Allocate(nNew * sizeof(Item_140896160), 4));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned && pData)
            {
                void* const pMemory = pData;
                reinterpret_cast<IMemory_140896160*>((IMemory_140896160**)&g_0000000141C1DCD0)->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void Resize(unsigned long long nCount);
};

// 0x0000000140896160
void Vector_140896160::Resize(unsigned long long nCount)
{
    if (nCount < nSize)
    {
        Item_140896160* const pFirst = pData + nCount;
        Item_140896160* const pLast = pData + nSize;
        if (pFirst != pLast)
        {
            const long long nRest = pData + nSize - pLast;
            memcpy(pFirst, pLast, nRest * sizeof(Item_140896160));
            nSize = pFirst + nRest - pData;
        }
    }
    else if (nCount > nSize)
    {
        Reserve(nCount);
        for (Item_140896160 *p = pData + nSize, *pEnd = pData + nCount; p != pEnd; ++p)
            new (p) Item_140896160();
        nSize = nCount;
    }
}
