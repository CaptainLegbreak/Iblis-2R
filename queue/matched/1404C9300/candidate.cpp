// iblis: std:c++17
#include <new>

// What an element holds after its key.
struct Body_1404CEF70
{
    char a[0x2A8];

    Body_1404CEF70(Body_1404CEF70&& tOther);   // 0x00000001404C9D90
    ~Body_1404CEF70();   // 0x00000001404C1DC0
};
struct Item_1404CEF70
{
    unsigned long long nKey;                // 0x00
    Body_1404CEF70 t08;                     // 0x08

    Item_1404CEF70(const unsigned long long& n, Body_1404CEF70&& t) : nKey(n), t08(static_cast<Body_1404CEF70&&>(t)) {}
    Item_1404CEF70(Item_1404CEF70&& tOther) : nKey(tOther.nKey), t08(static_cast<Body_1404CEF70&&>(tOther.t08)) {}
    void MoveFrom(Item_1404CEF70& tOther);   // 0x00000001404CAB50
};
// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1404CEF70
{
    Item_1404CEF70* pFirst;                 // 0x00
    Item_1404CEF70* pAssign;                // 0x08
    Item_1404CEF70* pLast;                  // 0x10
};
struct Array_1404C6710;
void sub_00000001404C55E0(Array_1404C6710* pArray, unsigned long long nWanted);   // 0x00000001404C55E0

static inline void Construct(Item_1404CEF70* pFirst, Item_1404CEF70* pAssign, Item_1404CEF70&& t)
{
    if (pFirst == pAssign)
        new (pAssign) Item_1404CEF70(static_cast<Item_1404CEF70&&>(t));
    else
    {
        Item_1404CEF70 tNew(static_cast<Item_1404CEF70&&>(t));
        pFirst->MoveFrom(tNew);
    }
}
struct Vector_1404CEF70
{
    Item_1404CEF70* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Item_1404CEF70* begin() { return pData; }
    Item_1404CEF70* end() { return pData + nSize; }
    Gap_1404CEF70 InsertGap(Item_1404CEF70* pWhere);   // 0x00000001404CEF70
// iblis: differs the count: its definition takes one, but every caller asks for one element and the link step dropped the argument

    void PushBack(Item_1404CEF70&& t)
    {
        if (nSize == nCapacity)
            sub_00000001404C55E0((Array_1404C6710*)this, nCapacity + 1);
        new (pData + nSize) Item_1404CEF70(static_cast<Item_1404CEF70&&>(t));
        ++nSize;
    }
    Item_1404CEF70* Insert(Item_1404CEF70* pWhere, Item_1404CEF70&& t)
    {
        const long long nIndex = pWhere - pData;
        const Gap_1404CEF70 tGap = InsertGap(pWhere);
        Construct(tGap.pFirst, tGap.pAssign, static_cast<Item_1404CEF70&&>(t));
        return pData + nIndex;
    }
};
struct Place_1404C9300
{
    Item_1404CEF70* pItem;                  // 0x00
    bool bInserted;                         // 0x08
};
// A sorted array used as a map.
struct Map_1404C9300
{
    Vector_1404CEF70 tItems;                // 0x00

    Item_1404CEF70* LowerBound(const unsigned long long& nKey)
    {
        Item_1404CEF70* pFirst = tItems.begin();
        Item_1404CEF70* pLast = tItems.end();
        while (pFirst != pLast)
        {
            Item_1404CEF70* const pMid = pFirst + (pLast - pFirst) / 2;
            if (pMid->nKey < nKey)
                pFirst = pMid + 1;
            else
                pLast = pMid;
        }
        return pFirst;
    }
    Place_1404C9300 Emplace(const unsigned long long& nKey, Body_1404CEF70&& tBody);
};

// Puts a new element in its place, unless the key is there already.
// 0x00000001404C9300
Place_1404C9300 Map_1404C9300::Emplace(const unsigned long long& nKey, Body_1404CEF70&& tBody)
{
    Item_1404CEF70* const pBegin = tItems.begin();
    Item_1404CEF70* const pEnd = tItems.end();
    Item_1404CEF70 t(nKey, static_cast<Body_1404CEF70&&>(tBody));
    Item_1404CEF70* const p = LowerBound(t.nKey);
    const long long nIndex = p - pBegin;
    if (p == pEnd)
    {
        tItems.PushBack(static_cast<Item_1404CEF70&&>(t));
        return {tItems.pData + nIndex, true};
    }
    if (!(t.nKey < p->nKey))
        return {p, false};
    return {tItems.Insert(p, static_cast<Item_1404CEF70&&>(t)), true};
}
