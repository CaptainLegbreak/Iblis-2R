#include <xmmintrin.h>
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Item_140644D30
{
    __m128 a00[3];                          // 0x00
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140644D30
{
    Item_140644D30* pFirst;                           // 0x00
    Item_140644D30* pAssign;                          // 0x08
    Item_140644D30* pLast;                            // 0x10
};

struct Vector_140644D30
{
    Item_140644D30* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Gap_140644D30 InsertGap(Item_140644D30* pWhere, unsigned long long nCount);   // 0x0000000140644D30

    void Erase(Item_140644D30* pFirst, Item_140644D30* pLast)
    {
        if (pFirst != pLast)
        {
            Item_140644D30* pEnd = pData + nSize;
            unsigned long long nTail = pEnd - pLast;
            memcpy(pFirst, pLast, nTail * sizeof(Item_140644D30));
            nSize = (pFirst + nTail) - pData;
        }
    }
    static __forceinline void FillN(Item_140644D30* p, long long n, const Item_140644D30& tValue)
    {
        for (; n > 0; --n, ++p)
            *p = tValue;
    }
    static __forceinline void Fill(Item_140644D30* p, Item_140644D30* pEnd, const Item_140644D30& tValue)
    {
        for (; p != pEnd; ++p)
            *p = tValue;
    }
    void Insert(Item_140644D30* pWhere, unsigned long long nCount, const Item_140644D30& tValue)
    {
        Gap_140644D30 tGap = InsertGap(pWhere, nCount);
        Item_140644D30* pAssign = tGap.pAssign;
        FillN(tGap.pFirst, pAssign - tGap.pFirst, tValue);
        Fill(pAssign, tGap.pLast, tValue);
    }
    void Resize(unsigned long long nNew, const Item_140644D30& tValue);
};

// Grows the array to nNew elements, filling the new ones with tValue, or shrinks it to nNew.
// 0x0000000140647060
void Vector_140644D30::Resize(unsigned long long nNew, const Item_140644D30& tValue)
{
    if (nNew < nSize)
        Erase(pData + nNew, pData + nSize);
    else if (nNew > nSize)
        Insert(pData + nSize, nNew - nSize, tValue);
}
