// iblis: std:c++17
#include <new>
struct RefCount_1404C6250;
struct SharedPtr_1404C6250
{
    void* pObject;                          // 0x00
    RefCount_1404C6250* pRep;               // 0x08

    __forceinline SharedPtr_1404C6250(SharedPtr_1404C6250&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
};
struct Holder_1404C6250
{
    void* pKey;                             // 0x00
    SharedPtr_1404C6250 tShared;            // 0x08

    __forceinline Holder_1404C6250(Holder_1404C6250&& tOther) : pKey(tOther.pKey), tShared(static_cast<SharedPtr_1404C6250&&>(tOther.tShared)) {}
};
Holder_1404C6250* sub_00000001404C6250(Holder_1404C6250* pThis, Holder_1404C6250* pOther);   // 0x00000001404C6250
// Where the gap was opened: elements before pMemory are live, the rest is raw memory.
struct Gap_1404C4EF0
{
    Holder_1404C6250* pFirst;               // 0x00
    Holder_1404C6250* pMemory;              // 0x08
    Holder_1404C6250* pLast;                // 0x10
};
struct Array_1404C6780;
void* sub_00000001404C6780(Array_1404C6780* pArray, unsigned long long nMin);   // 0x00000001404C6780
struct Element_1404C9920;
void sub_00000001404C9920(Element_1404C9920* pFirst, Element_1404C9920* pLast);   // 0x00000001404C9920
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Table_1404C4EF0
{
    Holder_1404C6250* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Holder_1404C6250* CopyRange(Holder_1404C6250* p, Holder_1404C6250* pEnd, Holder_1404C6250* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Holder_1404C6250(static_cast<Holder_1404C6250&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Holder_1404C6250* pFirst, Holder_1404C6250* pLast, Holder_1404C6250* pTo)
    {
        while (pLast != pFirst)
            sub_00000001404C6250(--pTo, --pLast);
    }
    Gap_1404C4EF0 sub_00000001404C67F0(Holder_1404C6250* pWhere, unsigned long long nWanted);
};

// Opens a gap for one element at a place in the array, growing the storage when it is full.
// 0x00000001404C67F0
Gap_1404C4EF0 Table_1404C4EF0::sub_00000001404C67F0(Holder_1404C6250* pWhere, unsigned long long nWanted)
{
    unsigned long long nCount = 1; if (nWanted != nCount) __assume(0);
    Gap_1404C4EF0 tGap;
    const unsigned long long nIndex = pWhere - pData;
    const unsigned long long nOld = nSize;
    nSize += nCount;
    unsigned long long nNew = nSize;
    if (nNew <= nCapacity)
    {
        if (nIndex + nCount < nOld)
        {
            CopyRange(pData + (nOld - nCount), pData + nOld, pData + nOld);
            MoveBackward(pWhere, pData + (nOld - nCount), pData + nOld);
            tGap.pFirst = pWhere;
            tGap.pMemory = pWhere + nCount;
            tGap.pLast = pWhere + nCount;
        }
        else
        {
            CopyRange(pWhere, pData + nOld, pData + (nIndex + nCount));
            tGap.pFirst = pWhere;
            tGap.pMemory = pData + nOld;
            tGap.pLast = pData + (nIndex + nCount);
        }
    }
    else
    {
        Holder_1404C6250* const pNew = static_cast<Holder_1404C6250*>(sub_00000001404C6780(reinterpret_cast<Array_1404C6780*>(this), nOld + nCount));
        Holder_1404C6250* const pFirst = CopyRange(pData, pWhere, pNew);
        Holder_1404C6250* const pAfter = pFirst + nCount;
        CopyRange(pWhere, pData + nOld, pAfter);
        sub_00000001404C9920(reinterpret_cast<Element_1404C9920*>(pData), reinterpret_cast<Element_1404C9920*>(pData + nOld));
        if (!bNotOwned)
        {
            void* const pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pMemory = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}
