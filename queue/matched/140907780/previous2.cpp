// iblis: std:c++17
// sets the number of elements: drops the ones past it, or adds empty ones
#include <new>
struct IMemory_140907780
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0
// iblis: differs the same global, seen through the types this unit names

struct Item_140907780
{
    void* p00 = nullptr;                    // 0x00
    void* p08 = nullptr;                    // 0x08
};
extern "C" void* memcpy(void* pTo, const void* pFrom, unsigned long long nSize);   // 0x00000001415714E0

struct Vector_140907780
{
    Item_140907780* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        return !nBytes ? nullptr : reinterpret_cast<IMemory_140907780*>((IMemory_140907780**)&g_0000000141D0CEA0)->Allocate(nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_140907780* p, Item_140907780* pEnd, Item_140907780* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140907780(*p);
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140907780* const pNew = static_cast<Item_140907780*>(Allocate(nNew * sizeof(Item_140907780), 4));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned && pData)
            {
                void* const pMemory = pData;
                reinterpret_cast<IMemory_140907780*>((IMemory_140907780**)&g_0000000141D0CEA0)->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void Resize(unsigned long long nCount);
};

// 0x0000000140907780
void Vector_140907780::Resize(unsigned long long nCount)
{
    if (nCount < nSize)
    {
        Item_140907780* const pFirst = pData + nCount;
        Item_140907780* const pLast = pData + nSize;
        if (pFirst != pLast)
        {
            const long long nRest = pData + nSize - pLast;
            memcpy(pFirst, pLast, nRest * sizeof(Item_140907780));
            nSize = pFirst + nRest - pData;
        }
    }
    else if (nCount > nSize)
    {
        Reserve(nCount);
        for (Item_140907780 *p = pData + nSize, *pEnd = pData + nCount; p != pEnd; ++p)
            new (p) Item_140907780();
        nSize = nCount;
    }
}
