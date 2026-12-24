#include <xmmintrin.h>
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Item_1405D53C0
{
    __m128 a00[3];                          // 0x00
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1405D53C0
{
    Item_1405D53C0* pFirst;                           // 0x00
    Item_1405D53C0* pAssign;                          // 0x08
    Item_1405D53C0* pLast;                            // 0x10
};

struct Vector_1405D53C0
{
    Item_1405D53C0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Gap_1405D53C0 InsertGap(Item_1405D53C0* pWhere, unsigned long long nCount);   // 0x00000001405D53C0

    void Erase(Item_1405D53C0* pFirst, Item_1405D53C0* pLast)
    {
        if (pFirst != pLast)
        {
            Item_1405D53C0* pEnd = pData + nSize;
            unsigned long long nTail = pEnd - pLast;
            memcpy(pFirst, pLast, nTail * sizeof(Item_1405D53C0));
            nSize = (pFirst + nTail) - pData;
        }
    }
    static __forceinline void FillN(Item_1405D53C0* p, long long n, const Item_1405D53C0& tValue)
    {
        for (; n > 0; --n, ++p)
            *p = tValue;
    }
    static __forceinline void Fill(Item_1405D53C0* p, Item_1405D53C0* pEnd, const Item_1405D53C0& tValue)
    {
        for (; p != pEnd; ++p)
            *p = tValue;
    }
    void Insert(Item_1405D53C0* pWhere, unsigned long long nCount, const Item_1405D53C0& tValue)
    {
        Gap_1405D53C0 tGap = InsertGap(pWhere, nCount);
        Item_1405D53C0* pAssign = tGap.pAssign;
        FillN(tGap.pFirst, pAssign - tGap.pFirst, tValue);
        Fill(pAssign, tGap.pLast, tValue);
    }
    void Resize(unsigned long long nNew, const Item_1405D53C0& tValue);
};

// Grows the array to nNew elements, filling the new ones with tValue, or shrinks it to nNew.
// 0x00000001405D76B0
void Vector_1405D53C0::Resize(unsigned long long nNew, const Item_1405D53C0& tValue)
{
    if (nNew < nSize)
        Erase(pData + nNew, pData + nSize);
    else if (nNew > nSize)
        Insert(pData + nSize, nNew - nSize, tValue);
}
