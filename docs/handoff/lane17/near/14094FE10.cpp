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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Frame_1408DE4E0 { float a[12]; };
struct Item_1408DE4E0
{
    int n00;                                // 0x00
    char pad04[12]; Frame_1408DE4E0 t10;
    __forceinline Item_1408DE4E0& operator=(const Item_1408DE4E0& t)
    {
        n00 = t.n00;
        typedef Frame_1408DE4E0 F; *(F*)((char*)this + 16) = *(const F*)((const char*)&t + 16);
        return *this;
    }
    __forceinline Item_1408DE4E0& operator=(Item_1408DE4E0&& t)
    {
        const int n = t.n00; n00 = n;
        { struct alignas(16) F { float x[12]; }; struct G { float x[12]; }; const F& k = *(const F*)((const char*)&t + 16); *(G*)((char*)this + 16) = *(const G*)&k; }
        return *this;
    }
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1408DE4E0
{
    Item_1408DE4E0* pFirst;                 // 0x00
    Item_1408DE4E0* pAssign;                // 0x08
    Item_1408DE4E0* pLast;                  // 0x10
};

struct Array_1404CF800;
void* sub_00000001404CF800(Array_1404CF800* pThis, unsigned long long nRequired);   // 0x00000001404CF800

struct Vector_1408DE4E0
{
    Item_1408DE4E0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Item_1408DE4E0* CopyRange(Item_1408DE4E0* p, Item_1408DE4E0* pEnd, Item_1408DE4E0* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            *pTo = *p;
        return pTo;
    }
    static __forceinline Item_1408DE4E0* CopyTail(Item_1408DE4E0* const& pIn, Item_1408DE4E0* pEnd, Item_1408DE4E0* pTo)
    {
        Item_1408DE4E0* p = pIn;
        for (; p != pEnd; ++p)
        {
            const Item_1408DE4E0& t = *p;
            *pTo = t;
            ++pTo;
        }
        return pTo;
    }
    static __forceinline void MoveBackward(Item_1408DE4E0* pFirst, Item_1408DE4E0* pLast, Item_1408DE4E0* pTo)
    {
        while (pLast != pFirst)
            *--pTo = static_cast<Item_1408DE4E0&&>(*--pLast);
    }
    Gap_1408DE4E0 InsertGap(Item_1408DE4E0* pWhere);
};

// 0x00000001408DE4E0
Gap_1408DE4E0 Vector_1408DE4E0::InsertGap(Item_1408DE4E0* pWhere)
{
    unsigned long long nCount = 1;
    Gap_1408DE4E0 tGap;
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
        Item_1408DE4E0* const pNew = static_cast<Item_1408DE4E0*>(sub_00000001404CF800(reinterpret_cast<Array_1404CF800*>(this), nSize));
        Item_1408DE4E0* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_1408DE4E0* const pAfter = pFirst + nCount;
        CopyRange(pWhere, pData + nOld, pAfter);
        if (!bNotOwned)
        {
            void* const pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}
