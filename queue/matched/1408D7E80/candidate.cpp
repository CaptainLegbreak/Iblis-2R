// iblis: std:c++17
#include <new>
// opens a gap for some elements at a place in the array, growing the storage when it is full
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Owned_1408D77E0
{
    void* pObject;

    Owned_1408D77E0(Owned_1408D77E0&& tOther) : pObject(tOther.pObject) { tOther.pObject = nullptr; }
};

struct Head_1408D77E0
{
    int a[8];
};

struct Object_1408D77E0
{
    void* pUnknown00;                       // 0x00
    Head_1408D77E0 tHead;                   // 0x08
    Owned_1408D77E0 tOwned28;               // 0x28
    Owned_1408D77E0 tOwned30;               // 0x30
    Owned_1408D77E0 tOwned38;               // 0x38
    Owned_1408D77E0 tOwned40;               // 0x40
    Owned_1408D77E0 tOwned48;               // 0x48
    Owned_1408D77E0 tOwned50;               // 0x50
    Owned_1408D77E0 tOwned58;               // 0x58
    Owned_1408D77E0 tOwned60;               // 0x60

    Object_1408D77E0(Object_1408D77E0&& tOther) = default;
};
void sub_00000001408D77E0(Object_1408D77E0* pObject);   // 0x00000001408D77E0
struct Record_1408D76D0
{
    Record_1408D76D0& operator=(Record_1408D76D0&& other);   // 0x00000001408D76D0
};
struct Array_1408D6EE0;
void* sub_00000001408D6EE0(Array_1408D6EE0* pArray, unsigned long long nMinimum);   // 0x00000001408D6EE0

// The body is here because the compiler of the original knew which registers it leaves alone.
// 0x00000001408D7550
static __declspec(noinline) Object_1408D77E0* sub_00000001408D7550(Object_1408D77E0* pFirst, Object_1408D77E0* pLast, Object_1408D77E0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) Object_1408D77E0((Object_1408D77E0&&)*pFirst);
    return pDest;
}

typedef Object_1408D77E0 Item_1408D7E80;

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1408D7E80
{
    Item_1408D7E80* pFirst;                 // 0x00
    Item_1408D7E80* pAssign;                // 0x08
    Item_1408D7E80* pLast;                  // 0x10
};
struct Vector_1408D7E80
{
    Item_1408D7E80* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Item_1408D7E80* CopyRange(Item_1408D7E80* p, Item_1408D7E80* pEnd, Item_1408D7E80* pTo)
    {
        return sub_00000001408D7550(p, pEnd, pTo);
    }
    static __forceinline void DestroyRange(Item_1408D7E80* p, Item_1408D7E80* pEnd)
    {
        for (; p != pEnd; ++p)
            sub_00000001408D77E0(p);
    }
    static __forceinline void MoveBackward(Item_1408D7E80* pFirst, Item_1408D7E80* pLast, Item_1408D7E80* pTo)
    {
        while (pLast != pFirst)
        {
            --pLast;
            --pTo;
            *(Record_1408D76D0*)pTo = (Record_1408D76D0&&)*pLast;
        }
    }
    Gap_1408D7E80 InsertGap(Item_1408D7E80* pWhere, unsigned long long nCount);
};

// 0x00000001408D7E80
Gap_1408D7E80 Vector_1408D7E80::InsertGap(Item_1408D7E80* pWhere, unsigned long long nCount)
{
    Gap_1408D7E80 tGap;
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
        Item_1408D7E80* const pNew = static_cast<Item_1408D7E80*>(sub_00000001408D6EE0(reinterpret_cast<Array_1408D6EE0*>(this), nSize));
        Item_1408D7E80* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_1408D7E80* const pAfter = pFirst + nCount;
        CopyRange(pWhere, pData + nOld, pAfter);
        DestroyRange(pData, pData + nOld);
        if (!bNotOwned)
        {
            void* const pMemory = pData;
            if (pMemory)
                reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141D0CEA0)->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}
