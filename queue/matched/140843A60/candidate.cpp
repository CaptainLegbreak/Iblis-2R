// iblis: std:c++17
// finds the element with this key in the sorted table, or adds one in its place
#include <new>
#include <string.h>
struct IMemory_140843A60
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_140843A60* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Names_140843A60
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nBits;                        // 0x10

    void sub_000000014024D5D0(Names_140843A60* pOther);   // 0x000000014024D5D0
    __forceinline Names_140843A60(int) {}
    __forceinline Names_140843A60() : pData(nullptr), nSize(0), nBits(0) {}
    __forceinline ~Names_140843A60()
    {
        if (nBits >= 0)
        {
            sub_0000000140BB4BD0()->Free(pData);
        }
    }
    __forceinline Names_140843A60& operator=(Names_140843A60&& t)
    {
        if (this != &t)
        {
            if (nBits >= 0)
            {
                void* const pOld = pData;
                sub_0000000140BB4BD0()->Free(pOld);
                pData = nullptr;
            }
            sub_000000014024D5D0(&t);
        }
        return *this;
    }
};
struct Parts_140843A60
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nBits;                        // 0x10

    void sub_0000000140847410();   // 0x0000000140847410
    void sub_00000001408474B0(Parts_140843A60* pOther);   // 0x00000001408474B0
    __forceinline Parts_140843A60(int) {}
    __forceinline Parts_140843A60() : pData(nullptr), nSize(0), nBits(0) {}
    __forceinline ~Parts_140843A60() { sub_0000000140847410(); }
    __forceinline Parts_140843A60& operator=(Parts_140843A60&& t)
    {
        if (this != &t)
        {
            sub_0000000140847410();
            sub_00000001408474B0(&t);
        }
        return *this;
    }
};
struct Value_140843A60
{
    bool b00 = false;
    Names_140843A60 tNames;                         // 0x08
    Parts_140843A60 tParts;                         // 0x20

    __forceinline Value_140843A60() = default;
    __forceinline Value_140843A60(int) : tNames(0), tParts(0) {}
    __forceinline Value_140843A60& operator=(Value_140843A60&& t) { b00 = t.b00; tNames = static_cast<Names_140843A60&&>(t.tNames); tParts = static_cast<Parts_140843A60&&>(t.tParts); return *this; }
};
struct Blank_140843A60
{
    bool b;
    void* p[5];
};
struct Item_140843A60
{
    unsigned int n00;                       // 0x00
    Value_140843A60 tValue;                         // 0x08

    __forceinline Item_140843A60() : n00(0), tValue() {}
    __forceinline Item_140843A60(int) : n00(0), tValue(0) { Blank_140843A60& t = *reinterpret_cast<Blank_140843A60*>(&tValue); t = Blank_140843A60(); memset(&tValue.b00, 0, 1); tValue.tNames.pData = nullptr; tValue.tNames.nSize = 0; tValue.tNames.nBits = 0; tValue.tParts.pData = nullptr; tValue.tParts.nSize = 0; tValue.tParts.nBits = 0; }
    __forceinline Item_140843A60& operator=(Item_140843A60&& t) { n00 = t.n00; tValue = static_cast<Value_140843A60&&>(t.tValue); return *this; }
};
void sub_0000000140847960(Item_140843A60* pFirst, Item_140843A60* pLast, Item_140843A60* pTo);   // 0x0000000140847960
void sub_0000000140847010(Item_140843A60* pFirst, Item_140843A60* pLast);   // 0x0000000140847010
// iblis: differs the same function, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140843A60
{
    Item_140843A60* pFirst;                           // 0x00
    Item_140843A60* pAssign;                          // 0x08
    Item_140843A60* pLast;                            // 0x10
};

struct Vector_140843A60
{
    Item_140843A60* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    Gap_140843A60 sub_0000000140847210(Item_140843A60* pWhere);   // 0x0000000140847210
};
extern Vector_140843A60 g_0000000141E4B1F8;   // 0x0000000141E4B1F8
// iblis: differs the same global, seen through the types this unit names

__forceinline void Reserve_140843A60(Vector_140843A60& t, unsigned long long nWanted)
{
    if (nWanted > t.nCapacity)
    {
        const unsigned long long nNew = t.nCapacity + t.nCapacity / 2 < nWanted ? nWanted : t.nCapacity + t.nCapacity / 2;
        t.nCapacity = nNew;
        Item_140843A60* const pNew = static_cast<Item_140843A60*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Item_140843A60), 16));
        sub_0000000140847960(t.pData, t.pData + t.nSize, pNew);
        sub_0000000140847010(t.pData, t.pData + t.nSize);
        if (!t.bNotOwned)
        {
            void* const pMemory = t.pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        t.pData = pNew;
        t.bNotOwned = 0;
    }
}

// 0x0000000140843A60
Item_140843A60* sub_0000000140843A60(void* pThis, const unsigned int& nKey)
{
    Vector_140843A60& t = g_0000000141E4B1F8;
    Item_140843A60* pLower = t.pData;
    Item_140843A60* const pEnd = t.pData + t.nSize;
    Item_140843A60* pLast = pLower + t.nSize;
    while (pLower != pLast)
    {
        Item_140843A60* pMiddle = pLower + (pLast - pLower) / 2;
        if (pMiddle->n00 < nKey)
            pLower = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    if (pLower == pEnd)
    {
        if (t.nSize == t.nCapacity)
            Reserve_140843A60(t, t.nCapacity + 1);
        Item_140843A60* const pNew = t.pData + t.nSize;
        new (pNew) Item_140843A60();
        ++t.nSize;
        return pNew;
    }
    if (nKey >= pLower->n00)
        return pLower;
    const long long nAt = pLower - t.pData;
    const Gap_140843A60 tGap = t.sub_0000000140847210(pLower);
    Item_140843A60* const pLive = tGap.pFirst;
    Item_140843A60* const pRaw = tGap.pAssign;
    if (pLive == pRaw)
        new (pRaw) Item_140843A60(0);
    else
        *pLive = Item_140843A60();
    return t.pData + nAt;
}
