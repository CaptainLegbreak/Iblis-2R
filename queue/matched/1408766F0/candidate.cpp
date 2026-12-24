// iblis: std:c++17
// finds the element with this key in the sorted table, or adds one in its place
#include <new>
struct IMemory_1408766F0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1408766F0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nBits;               // 0x10
    char aText[0xA0];                       // 0x18

    String_14007A040(String_14007A040&& t);   // 0x000000014025D300
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
    __forceinline String_14007A040& operator=(String_14007A040&& t) { MoveFrom(t); return *this; }
    // iblis: differs the same function, seen through the types this unit names
    __forceinline String_14007A040()
    {
        nSize = 0;
        pData = aText;
        *pData = 0;
        nBits = 0x800000000000009A;
    }
    __forceinline ~String_14007A040()
    {
        if (static_cast<__int64>(nBits) >= 0)
        {
            void* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Item_1408766F0
{
    unsigned int n00;                       // 0x00
    String_14007A040 tText;                         // 0x08

    __forceinline Item_1408766F0() : n00(0) {}
    __forceinline Item_1408766F0(Item_1408766F0&& t) : n00(t.n00), tText(static_cast<String_14007A040&&>(t.tText)) {}
    __forceinline Item_1408766F0& operator=(Item_1408766F0&& t) { n00 = t.n00; tText = static_cast<String_14007A040&&>(t.tText); return *this; }
};
void sub_00000001407C3CD0(Item_1408766F0* pFirst, Item_1408766F0* pLast);   // 0x00000001407C3CD0
// iblis: differs the same function, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1408766F0
{
    Item_1408766F0* pFirst;                           // 0x00
    Item_1408766F0* pAssign;                          // 0x08
    Item_1408766F0* pLast;                            // 0x10
};

struct Array_14152D010
{
    Item_1408766F0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void MoveRange(Item_1408766F0* pTo, Item_1408766F0* p, unsigned long long n)
    {
        Item_1408766F0* const pEnd = p + n;
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1408766F0(static_cast<Item_1408766F0&&>(*p));
    }
    Gap_1408766F0 InsertGap(Item_1408766F0* pWhere);   // 0x0000000140883100
    // iblis: differs the same function, seen through the types this unit names
};
extern Array_14152D010 g_0000000141D5F9A0;   // 0x0000000141D5F9A0

__forceinline void Reserve_1408766F0(Array_14152D010& t, unsigned long long nWanted)
{
    if (nWanted > t.nCapacity)
    {
        const unsigned long long nGrown = t.nCapacity + t.nCapacity / 2;
        const unsigned long long nNew = nGrown >= nWanted ? nGrown : nWanted;
        t.nCapacity = nNew;
        Item_1408766F0* const pNew = static_cast<Item_1408766F0*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Item_1408766F0), 16));
        Array_14152D010::MoveRange(pNew, t.pData, t.nSize);
        sub_00000001407C3CD0(t.pData, t.pData + t.nSize);
        if (!t.bNotOwned)
        {
            void* const pMemory = t.pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        t.pData = pNew;
        t.bNotOwned = 0;
    }
}

// 0x00000001408766F0
Item_1408766F0* sub_00000001408766F0(void* pThis, const unsigned int& nKey)
{
    Array_14152D010& t = g_0000000141D5F9A0;
    Item_1408766F0* pLower = t.pData;
    Item_1408766F0* const pEnd = t.pData + t.nSize;
    Item_1408766F0* pLast = pLower + t.nSize;
    while (pLower != pLast)
    {
        Item_1408766F0* pMiddle = pLower + (pLast - pLower) / 2;
        if (pMiddle->n00 < nKey)
            pLower = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    if (pLower == pEnd)
    {
        if (t.nSize == t.nCapacity)
            Reserve_1408766F0(t, t.nCapacity + 1);
        Item_1408766F0* const pNew = t.pData + t.nSize;
        new (pNew) Item_1408766F0();
        ++t.nSize;
        return pNew;
    }
    if (nKey >= pLower->n00)
        return pLower;
    const long long nAt = pLower - t.pData;
    const Gap_1408766F0 tGap = t.InsertGap(pLower);
    struct W_pLive_12 { Item_1408766F0* v; }; W_pLive_12 w_pLive; w_pLive.v = tGap.pFirst; Item_1408766F0*& pLive = w_pLive.v;
    Item_1408766F0* const pRaw = tGap.pAssign;
    if (pLive == pRaw)
        new (pRaw) Item_1408766F0();
    else
        *pLive = Item_1408766F0();
    return t.pData + nAt;
}
