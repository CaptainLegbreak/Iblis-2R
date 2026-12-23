// iblis: std:c++17
// opens a gap for one element at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_140705590
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140705590
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140705590* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140705590* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Part_140705590
{
    void* a00[3];                           // 0x00

    Part_140705590(Part_140705590&& t);   // 0x0000000140705870
};
struct String_1402A5050
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aText[0xA0];                       // 0x18

    __forceinline String_1402A5050()
    {
        nLength = 0;
        pText = aText;
        *reinterpret_cast<unsigned long long*>(&pText + 2) = 0x800000000000009A;
        aText[0] = 0;
    }
    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
};
void Clear(void* pItem);   // 0x0000000140704D10
// iblis: differs the same function, seen through the types this unit names
struct Part1_140705590
{
    Part_140705590 tPart;                           // 0x00
    bool bD0;                               // 0x18

    __forceinline Part1_140705590(Part1_140705590&& t) : tPart(static_cast<Part_140705590&&>(t.tPart)), bD0(t.bD0) {}
};
struct Object_140705110
{
    String_1402A5050 tText;                 // 0x00
    Part1_140705590 tB8;                            // 0xB8

    Object_140705110(Object_140705110&& t) = default;
    __forceinline ~Object_140705110() { Clear(reinterpret_cast<void**>(this) + 0); }
};
Object_140705110* sub_0000000140705EF0(const Object_140705110* pFirst, const Object_140705110* pLast, Object_140705110* pDest);   // 0x0000000140705EF0
Object_140705110* sub_0000000140705110(Object_140705110* pThis, Object_140705110* pOther);   // 0x0000000140705110

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140705590
{
    Object_140705110* pFirst;                           // 0x00
    Object_140705110* pAssign;                          // 0x08
    Object_140705110* pLast;                            // 0x10
};

struct Vector_140705590
{
    Object_140705110* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140705590* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_140705590*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140705590**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void DestroyRange(Object_140705110* p, Object_140705110* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Object_140705110();
    }
    static __forceinline Object_140705110* MoveRange(Object_140705110* p, Object_140705110* pEnd, Object_140705110* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Object_140705110(static_cast<Object_140705110&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Object_140705110* pFirst, Object_140705110* pLast, Object_140705110* pTo)
    {
        while (pLast != pFirst)
            sub_0000000140705110(--pTo, --pLast);
    }
    Gap_140705590 InsertGap(Object_140705110* pWhere, unsigned long long nWanted);
};

// 0x0000000140705590
Gap_140705590 Vector_140705590::InsertGap(Object_140705110* pWhere, unsigned long long nWanted)
{
    unsigned long long nCount = 1;
    if (nWanted != nCount)
        __assume(0);   // every caller asks for one
    Gap_140705590 tGap;
    const unsigned long long nIndex = pWhere - pData;
    const unsigned long long nOld = nSize;
    nSize += nCount;
    unsigned long long nNew = nSize;
    if (nNew <= nCapacity)
    {
        if (nIndex + nCount < nOld)
        {
            sub_0000000140705EF0(pData + (nOld - nCount), pData + nOld, pData + nOld);
            MoveBackward(pWhere, pData + (nOld - nCount), pData + nOld);
            tGap.pFirst = pWhere;
            tGap.pAssign = pWhere + nCount;
            tGap.pLast = pWhere + nCount;
        }
        else
        {
            MoveRange(pWhere, pData + nOld, pData + (nIndex + nCount));
            tGap.pFirst = pWhere;
            tGap.pAssign = pData + nOld;
            tGap.pLast = pData + (nIndex + nCount);
        }
    }
    else
    {
        const unsigned long long nGrown = nCapacity + nCapacity / 2;
        const unsigned long long& nMax = nGrown >= nNew ? nGrown : nNew;
        nNew = nMax;
        nCapacity = nNew;
        Object_140705110* const pNew = static_cast<Object_140705110*>(Allocate(nNew * sizeof(Object_140705110), 16));
        Object_140705110* const pFirst = sub_0000000140705EF0(pData, pWhere, pNew);
        Object_140705110* const pAfter = pFirst + nCount;
        sub_0000000140705EF0(pWhere, pData + nOld, pAfter);
        DestroyRange(pData, pData + nOld);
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
