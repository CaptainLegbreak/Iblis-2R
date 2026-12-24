// iblis: std:c++17
// opens a gap for one element at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_140695940
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140695940
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140695940* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140695940* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Part_140695940
{
    void* a00[3];                           // 0x00

    Part_140695940(Part_140695940&& t);   // 0x0000000140695C20
};
struct String_14025D300
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aText[0xA0];                       // 0x18

    __forceinline String_14025D300()
    {
        nLength = 0;
        pText = aText;
        *reinterpret_cast<unsigned long long*>(&pText + 2) = 0x800000000000009A;
        aText[0] = 0;
    }
    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
};
void Clear(void* pItem);   // 0x00000001406950C0
// iblis: differs the same function, seen through the types this unit names
struct Part1_140695940
{
    Part_140695940 tPart;                           // 0x00
    bool bD0;                               // 0x18

    __forceinline Part1_140695940(Part1_140695940&& t) : tPart(static_cast<Part_140695940&&>(t.tPart)), bD0(t.bD0) {}
};
struct Object_1406954C0
{
    String_14025D300 tText;                 // 0x00
    Part1_140695940 tB8;                            // 0xB8

    Object_1406954C0(Object_1406954C0&& t) = default;
    __forceinline ~Object_1406954C0() { Clear(reinterpret_cast<void**>(this) + 0); }
};
Object_1406954C0* sub_00000001406962A0(const Object_1406954C0* pFirst, const Object_1406954C0* pLast, Object_1406954C0* pDest);   // 0x00000001406962A0
Object_1406954C0* sub_00000001406954C0(Object_1406954C0* pThis, Object_1406954C0* pOther);   // 0x00000001406954C0

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140695940
{
    Object_1406954C0* pFirst;                           // 0x00
    Object_1406954C0* pAssign;                          // 0x08
    Object_1406954C0* pLast;                            // 0x10
};

struct Vector_140695940
{
    Object_1406954C0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140695940* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_140695940*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140695940**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void DestroyRange(Object_1406954C0* p, Object_1406954C0* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Object_1406954C0();
    }
    static __forceinline Object_1406954C0* MoveRange(Object_1406954C0* p, Object_1406954C0* pEnd, Object_1406954C0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Object_1406954C0(static_cast<Object_1406954C0&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Object_1406954C0* pFirst, Object_1406954C0* pLast, Object_1406954C0* pTo)
    {
        while (pLast != pFirst)
            sub_00000001406954C0(--pTo, --pLast);
    }
    Gap_140695940 InsertGap(Object_1406954C0* pWhere, unsigned long long nWanted);
};

// 0x0000000140695940
Gap_140695940 Vector_140695940::InsertGap(Object_1406954C0* pWhere, unsigned long long nWanted)
{
    unsigned long long nCount = 1;
    if (nWanted != nCount)
        __assume(0);   // every caller asks for one
    Gap_140695940 tGap;
    const unsigned long long nIndex = pWhere - pData;
    const unsigned long long nOld = nSize;
    nSize += nCount;
    unsigned long long nNew = nSize;
    if (nNew <= nCapacity)
    {
        if (nIndex + nCount < nOld)
        {
            sub_00000001406962A0(pData + (nOld - nCount), pData + nOld, pData + nOld);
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
        Object_1406954C0* const pNew = static_cast<Object_1406954C0*>(Allocate(nNew * sizeof(Object_1406954C0), 16));
        Object_1406954C0* const pFirst = sub_00000001406962A0(pData, pWhere, pNew);
        Object_1406954C0* const pAfter = pFirst + nCount;
        sub_00000001406962A0(pWhere, pData + nOld, pAfter);
        DestroyRange(pData, pData + nOld);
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
