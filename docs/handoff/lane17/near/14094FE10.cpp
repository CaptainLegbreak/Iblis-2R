// Opens a gap for one element at a place in the array, growing the storage when it is full.
#include <xmmintrin.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Frame_14094FE10 { float a[12]; };
struct Item_14094FE10
{
    int n00;                                // 0x00
    char pad04[12]; Frame_14094FE10 t10;
    __forceinline Item_14094FE10& operator=(const Item_14094FE10& t)
    {
        n00 = t.n00;
        typedef Frame_14094FE10 F; *(F*)((char*)this + 16) = *(const F*)((const char*)&t + 16);
        return *this;
    }
    __forceinline Item_14094FE10& operator=(Item_14094FE10&& t)
    {
        const int n = t.n00; n00 = n;
        { struct alignas(16) F { float x[12]; }; struct G { float x[12]; }; const F& k = *(const F*)((const char*)&t + 16); *(G*)((char*)this + 16) = *(const G*)&k; }
        return *this;
    }
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_14094FE10
{
    Item_14094FE10* pFirst;                 // 0x00
    Item_14094FE10* pAssign;                // 0x08
    Item_14094FE10* pLast;                  // 0x10
};

struct Array_14053E0A0;
void* sub_000000014053E0A0(Array_14053E0A0* pThis, unsigned long long nRequired);   // 0x000000014053E0A0

struct Vector_14094FE10
{
    Item_14094FE10* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Item_14094FE10* CopyRange(Item_14094FE10* p, Item_14094FE10* pEnd, Item_14094FE10* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            *pTo = *p;
        return pTo;
    }
    static __forceinline Item_14094FE10* CopyTail(Item_14094FE10* const& pIn, Item_14094FE10* pEnd, Item_14094FE10* pTo)
    {
        Item_14094FE10* p = pIn;
        for (; p != pEnd; ++p)
        {
            const Item_14094FE10& t = *p;
            *pTo = t;
            ++pTo;
        }
        return pTo;
    }
    static __forceinline void MoveBackward(Item_14094FE10* pFirst, Item_14094FE10* pLast, Item_14094FE10* pTo)
    {
        while (pLast != pFirst)
            *--pTo = static_cast<Item_14094FE10&&>(*--pLast);
    }
    Gap_14094FE10 InsertGap(Item_14094FE10* pWhere);
};

// 0x000000014094FE10
Gap_14094FE10 Vector_14094FE10::InsertGap(Item_14094FE10* pWhere)
{
    unsigned long long nCount = 1;
    Gap_14094FE10 tGap;
    const unsigned long long nIndex = pWhere - pData;
    const unsigned long long nOld = nSize;
    nSize += nCount;
    if (nSize <= nCapacity)
    {
        if (nIndex + nCount < nOld)
        {
            CopyRange(pData + (nOld - nCount), pData + nOld, pData + nOld);
            MoveBackward(pWhere, pData + (nOld - nCount), pData + nOld);
            tGap.pFirst = pWhere;
            tGap.pAssign = pWhere + nCount;
            tGap.pLast = pWhere + nCount;
        }
        else
        {
            CopyRange(pWhere, pData + nOld, pData + (nIndex + nCount));
            tGap.pFirst = pWhere;
            tGap.pAssign = pData + nOld;
            tGap.pLast = pData + (nIndex + nCount);
        }
    }
    else
    {
        Item_14094FE10* const pNew = static_cast<Item_14094FE10*>(sub_000000014053E0A0(reinterpret_cast<Array_14053E0A0*>(this), nSize));
        Item_14094FE10* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_14094FE10* const pAfter = pFirst + nCount;
        CopyRange(pWhere, pData + nOld, pAfter);
        if (!bNotOwned)
        {
            void* const pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}
