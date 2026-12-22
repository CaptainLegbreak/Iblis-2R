// iblis: std:c++17
// finds the element with this key in the sorted table, or adds one in its place
#include <new>
struct IMemory_1408E7B20
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1408E7B20* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nBits;               // 0x10
    char aText[0xA0];                       // 0x18

    String_140088E90(String_140088E90&& t);   // 0x00000001402A5050
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
    __forceinline String_140088E90& operator=(String_140088E90&& t) { MoveFrom(t); return *this; }
    // iblis: differs the same function, seen through the types this unit names
    __forceinline String_140088E90()
    {
        nSize = 0;
        pData = aText;
        *pData = 0;
        nBits = 0x800000000000009A;
    }
    __forceinline ~String_140088E90()
    {
        if (static_cast<__int64>(nBits) >= 0)
        {
            void* const pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct Item_1408E7B20
{
    unsigned int n00;                       // 0x00
    String_140088E90 tText;                         // 0x08

    __forceinline Item_1408E7B20() : n00(0) {}
    __forceinline Item_1408E7B20(Item_1408E7B20&& t) : n00(t.n00), tText(static_cast<String_140088E90&&>(t.tText)) {}
    __forceinline Item_1408E7B20& operator=(Item_1408E7B20&& t) { n00 = t.n00; tText = static_cast<String_140088E90&&>(t.tText); return *this; }
};
void sub_0000000140834E10(Item_1408E7B20* pFirst, Item_1408E7B20* pLast);   // 0x0000000140834E10
// iblis: differs the same function, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1408E7B20
{
    Item_1408E7B20* pFirst;                           // 0x00
    Item_1408E7B20* pAssign;                          // 0x08
    Item_1408E7B20* pLast;                            // 0x10
};

struct Vector_1408F4530
{
    Item_1408E7B20* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void MoveRange(Item_1408E7B20* pTo, Item_1408E7B20* p, unsigned long long n)
    {
        Item_1408E7B20* const pEnd = p + n;
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1408E7B20(static_cast<Item_1408E7B20&&>(*p));
    }
    Gap_1408E7B20 InsertGap(Item_1408E7B20* pWhere);   // 0x00000001408F4530
    // iblis: differs the same function, seen through the types this unit names
};
extern Vector_1408F4530 g_0000000141E4EC50;   // 0x0000000141E4EC50
// iblis: differs the same global, seen through the types this unit names

__forceinline void Reserve_1408E7B20(Vector_1408F4530& t, unsigned long long nWanted)
{
    if (nWanted > t.nCapacity)
    {
        const unsigned long long nGrown = t.nCapacity + t.nCapacity / 2;
        const unsigned long long nNew = nGrown >= nWanted ? nGrown : nWanted;
        t.nCapacity = nNew;
        Item_1408E7B20* const pNew = static_cast<Item_1408E7B20*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Item_1408E7B20), 16));
        Vector_1408F4530::MoveRange(pNew, t.pData, t.nSize);
        sub_0000000140834E10(t.pData, t.pData + t.nSize);
        if (!t.bNotOwned)
        {
            void* const pMemory = t.pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        t.pData = pNew;
        t.bNotOwned = 0;
    }
}

// 0x00000001408E7B20
Item_1408E7B20* sub_00000001408E7B20(void* pThis, const unsigned int& nKey)
{
    Vector_1408F4530& t = g_0000000141E4EC50;
    Item_1408E7B20* pLower = t.pData;
    Item_1408E7B20* const pEnd = t.pData + t.nSize;
    Item_1408E7B20* pLast = pLower + t.nSize;
    while (pLower != pLast)
    {
        Item_1408E7B20* pMiddle = pLower + (pLast - pLower) / 2;
        if (pMiddle->n00 < nKey)
            pLower = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    if (pLower == pEnd)
    {
        if (t.nSize == t.nCapacity)
            Reserve_1408E7B20(t, t.nCapacity + 1);
        Item_1408E7B20* const pNew = t.pData + t.nSize;
        new (pNew) Item_1408E7B20();
        ++t.nSize;
        return pNew;
    }
    if (nKey >= pLower->n00)
        return pLower;
    const long long nAt = pLower - t.pData;
    const Gap_1408E7B20 tGap = t.InsertGap(pLower);
    struct W_pLive_12 { Item_1408E7B20* v; }; W_pLive_12 w_pLive; w_pLive.v = tGap.pFirst; Item_1408E7B20*& pLive = w_pLive.v;
    Item_1408E7B20* const pRaw = tGap.pAssign;
    if (pLive == pRaw)
        new (pRaw) Item_1408E7B20();
    else
        *pLive = Item_1408E7B20();
    return t.pData + nAt;
}
