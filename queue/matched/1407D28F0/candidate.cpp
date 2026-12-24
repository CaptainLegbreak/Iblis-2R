// iblis: std:c++17
// finds the element with this key in the sorted table, or adds one in its place
#include <new>
#include <string.h>
struct IMemory_1407D28F0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1407D28F0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Names_1407D28F0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nBits;                        // 0x10

    void sub_0000000140208280(Names_1407D28F0* pOther);   // 0x0000000140208280
    __forceinline Names_1407D28F0(int) {}
    __forceinline Names_1407D28F0() : pData(nullptr), nSize(0), nBits(0) {}
    __forceinline ~Names_1407D28F0()
    {
        if (nBits >= 0)
        {
            sub_0000000140B3AC60()->Free(pData);
        }
    }
    __forceinline Names_1407D28F0& operator=(Names_1407D28F0&& t)
    {
        if (this != &t)
        {
            if (nBits >= 0)
            {
                void* const pOld = pData;
                sub_0000000140B3AC60()->Free(pOld);
                pData = nullptr;
            }
            sub_0000000140208280(&t);
        }
        return *this;
    }
};
struct Parts_1407D28F0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nBits;                        // 0x10

    void sub_00000001407D62D0();   // 0x00000001407D62D0
    void sub_00000001407D6370(Parts_1407D28F0* pOther);   // 0x00000001407D6370
    __forceinline Parts_1407D28F0(int) {}
    __forceinline Parts_1407D28F0() : pData(nullptr), nSize(0), nBits(0) {}
    __forceinline ~Parts_1407D28F0() { sub_00000001407D62D0(); }
    __forceinline Parts_1407D28F0& operator=(Parts_1407D28F0&& t)
    {
        if (this != &t)
        {
            sub_00000001407D62D0();
            sub_00000001407D6370(&t);
        }
        return *this;
    }
};
struct Value_1407D28F0
{
    bool b00 = false;
    Names_1407D28F0 tNames;                         // 0x08
    Parts_1407D28F0 tParts;                         // 0x20

    __forceinline Value_1407D28F0() = default;
    __forceinline Value_1407D28F0(int) : tNames(0), tParts(0) {}
    __forceinline Value_1407D28F0& operator=(Value_1407D28F0&& t) { b00 = t.b00; tNames = static_cast<Names_1407D28F0&&>(t.tNames); tParts = static_cast<Parts_1407D28F0&&>(t.tParts); return *this; }
};
struct Blank_1407D28F0
{
    bool b;
    void* p[5];
};
struct Item_1407D28F0
{
    unsigned int n00;                       // 0x00
    Value_1407D28F0 tValue;                         // 0x08

    __forceinline Item_1407D28F0() : n00(0), tValue() {}
    __forceinline Item_1407D28F0(int) : n00(0), tValue(0) { Blank_1407D28F0& t = *reinterpret_cast<Blank_1407D28F0*>(&tValue); t = Blank_1407D28F0(); memset(&tValue.b00, 0, 1); tValue.tNames.pData = nullptr; tValue.tNames.nSize = 0; tValue.tNames.nBits = 0; tValue.tParts.pData = nullptr; tValue.tParts.nSize = 0; tValue.tParts.nBits = 0; }
    __forceinline Item_1407D28F0& operator=(Item_1407D28F0&& t) { n00 = t.n00; tValue = static_cast<Value_1407D28F0&&>(t.tValue); return *this; }
};
void sub_00000001407D6820(Item_1407D28F0* pFirst, Item_1407D28F0* pLast, Item_1407D28F0* pTo);   // 0x00000001407D6820
void sub_00000001407D5ED0(Item_1407D28F0* pFirst, Item_1407D28F0* pLast);   // 0x00000001407D5ED0
// iblis: differs the same function, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1407D28F0
{
    Item_1407D28F0* pFirst;                           // 0x00
    Item_1407D28F0* pAssign;                          // 0x08
    Item_1407D28F0* pLast;                            // 0x10
};

struct Array_14152C3D0
{
    Item_1407D28F0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    Gap_1407D28F0 sub_00000001407D60D0(Item_1407D28F0* pWhere);   // 0x00000001407D60D0
};
extern Array_14152C3D0 g_0000000141D5BF48;   // 0x0000000141D5BF48

__forceinline void Reserve_1407D28F0(Array_14152C3D0& t, unsigned long long nWanted)
{
    if (nWanted > t.nCapacity)
    {
        const unsigned long long nNew = t.nCapacity + t.nCapacity / 2 < nWanted ? nWanted : t.nCapacity + t.nCapacity / 2;
        t.nCapacity = nNew;
        Item_1407D28F0* const pNew = static_cast<Item_1407D28F0*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Item_1407D28F0), 16));
        sub_00000001407D6820(t.pData, t.pData + t.nSize, pNew);
        sub_00000001407D5ED0(t.pData, t.pData + t.nSize);
        if (!t.bNotOwned)
        {
            void* const pMemory = t.pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        t.pData = pNew;
        t.bNotOwned = 0;
    }
}

// 0x00000001407D28F0
Item_1407D28F0* sub_00000001407D28F0(void* pThis, const unsigned int& nKey)
{
    Array_14152C3D0& t = g_0000000141D5BF48;
    Item_1407D28F0* pLower = t.pData;
    Item_1407D28F0* const pEnd = t.pData + t.nSize;
    Item_1407D28F0* pLast = pLower + t.nSize;
    while (pLower != pLast)
    {
        Item_1407D28F0* pMiddle = pLower + (pLast - pLower) / 2;
        if (pMiddle->n00 < nKey)
            pLower = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    if (pLower == pEnd)
    {
        if (t.nSize == t.nCapacity)
            Reserve_1407D28F0(t, t.nCapacity + 1);
        Item_1407D28F0* const pNew = t.pData + t.nSize;
        new (pNew) Item_1407D28F0();
        ++t.nSize;
        return pNew;
    }
    if (nKey >= pLower->n00)
        return pLower;
    const long long nAt = pLower - t.pData;
    const Gap_1407D28F0 tGap = t.sub_00000001407D60D0(pLower);
    Item_1407D28F0* const pLive = tGap.pFirst;
    Item_1407D28F0* const pRaw = tGap.pAssign;
    if (pLive == pRaw)
        new (pRaw) Item_1407D28F0(0);
    else
        *pLive = Item_1407D28F0();
    return t.pData + nAt;
}
