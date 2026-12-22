// iblis: std:c++17
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern IAllocator_415AEB00 g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Array_1401EBDB0
{
    unsigned long long* pData;              // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Array_1401EBDB0() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    __forceinline ~Array_1401EBDB0()
    {
        if (!bNotOwned)
        {
            sub_0000000140BB4BD0()->Free(pData);
        }
    }
    __forceinline Array_1401EBDB0& operator=(Array_1401EBDB0&& tOther);
};
void sub_00000001401EBDB0(Array_1401EBDB0* pThis, Array_1401EBDB0* pOther);   // 0x00000001401EBDB0

__forceinline Array_1401EBDB0& Array_1401EBDB0::operator=(Array_1401EBDB0&& tOther)
{
    if (this != &tOther)
    {
        if (!bNotOwned)
        {
            unsigned long long* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
        sub_00000001401EBDB0(this, &tOther);
    }
    return *this;
}

struct Item_1409ABD60
{
    int nKey;                               // 0x00
    Array_1401EBDB0 tList;                  // 0x08

    __forceinline Item_1409ABD60() : nKey(0) {}
    __forceinline Item_1409ABD60& operator=(Item_1409ABD60&& tOther)
    {
        nKey = tOther.nKey;
        tList = static_cast<Array_1401EBDB0&&>(tOther.tList);
        return *this;
    }
};
Item_1409ABD60* sub_00000001409AC360(Item_1409ABD60* pFirst, Item_1409ABD60* pLast, Item_1409ABD60* pTo);   // 0x00000001409AC360
void sub_0000000140979C10(Item_1409ABD60* pFirst, Item_1409ABD60* pLast);   // 0x0000000140979C10

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1409ABD60
{
    Item_1409ABD60* pFirst;                 // 0x00
    Item_1409ABD60* pAssign;                // 0x08
    Item_1409ABD60* pLast;                  // 0x10
};

struct Ends_1409AB8F0
{
    Item_1409ABD60* pFirst;
    Item_1409ABD60* pAssign;
};

struct Vector_1409ABD60
{
    Item_1409ABD60* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        return !nBytes ? nullptr : (&g_0000000141D0CEA0)->Allocate(nBytes, nAlignment);
    }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Item_1409ABD60* pNew = static_cast<Item_1409ABD60*>(Allocate(nNew * sizeof(Item_1409ABD60), 8));
            sub_00000001409AC360(pData, pData + nSize, pNew);
            sub_0000000140979C10(pData, pData + nSize);
            if (!bNotOwned && pData)
            {
                void* pMemory = pData;
                (&g_0000000141D0CEA0)->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline Item_1409ABD60& EmplaceBack()
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Item_1409ABD60* pTo = new (pData + nSize) Item_1409ABD60();
        ++nSize;
        return *pTo;
    }
    Gap_1409ABD60 InsertGap(Item_1409ABD60* pWhere);   // 0x00000001409ABD60
    static __forceinline void Replace(Item_1409ABD60* p)
    {
        *p = Item_1409ABD60();
    }
    static __forceinline void FillAt(Item_1409ABD60* pFirst, Item_1409ABD60* pAssign)
    {
        if (pFirst == pAssign)
            new (pAssign) Item_1409ABD60();
        else
            *pFirst = Item_1409ABD60();
    }
    static __forceinline void FillNamed(Item_1409ABD60* pFirst, Item_1409ABD60* pAssign)
    {
        if (pFirst == pAssign)
            new (pAssign) Item_1409ABD60();
        else
        {
            Item_1409ABD60 tItem;
            *pFirst = static_cast<Item_1409ABD60&&>(tItem);
        }
    }
    __forceinline Item_1409ABD60* Open(Item_1409ABD60* pWhere, Item_1409ABD60*& pAssign)
    {
        Gap_1409ABD60 tGap = InsertGap(pWhere);
        pAssign = tGap.pAssign;
        return tGap.pFirst;
    }
    __forceinline Ends_1409AB8F0 OpenEnds(Item_1409ABD60* pWhere)
    {
        Gap_1409ABD60 tGap = InsertGap(pWhere);
        return Ends_1409AB8F0{ tGap.pFirst, tGap.pAssign };
    }
    __forceinline Item_1409ABD60* Insert(Item_1409ABD60* pWhere)
    {
        unsigned long long nIndex = pWhere - pData;
        Item_1409ABD60* pAssign;
        Item_1409ABD60* pFirst = Open(pWhere, pAssign);
        FillAt(pFirst, pAssign);
        return pData + nIndex;
    }
};

struct Map_1409AB8F0
{
    Vector_1409ABD60 tItems;

    Item_1409ABD60* sub_00000001409AB8F0(const int& nKey);
};

// Finds a key in the sorted array, or makes an empty entry for it in its place.
// 0x00000001409AB8F0
Item_1409ABD60* Map_1409AB8F0::sub_00000001409AB8F0(const int& nKey)
{
    Item_1409ABD60* pFirst = tItems.pData;
    Item_1409ABD60* pEnd = tItems.pData + tItems.nSize;
    Item_1409ABD60* pLast = pEnd;
    while (pFirst != pLast)
    {
        Item_1409ABD60* pMiddle = pFirst + (pLast - pFirst) / 2;
        if (pMiddle->nKey < nKey)
            pFirst = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    Item_1409ABD60* pResult;
    if (pFirst == pEnd)
        pResult = &tItems.EmplaceBack();
    else if (nKey < pFirst->nKey)
        pResult = tItems.Insert(pFirst);
    else
        pResult = pFirst;
    return pResult;
}
