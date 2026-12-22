// iblis: std:c++17
// finds the element with this key in the sorted table, or adds one in its place
#include <new>
struct IMemory_14051D760
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_14051D760* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct String_140088E90
{
    void* a00[7];                           // 0x00

    String_140088E90();   // 0x000000014008DB20
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
    __forceinline String_140088E90& operator=(String_140088E90&& t) { MoveFrom(t); return *this; }
    ~String_140088E90();   // 0x0000000140064A00
};
struct Names_14051D760
{
    String_140088E90 a00[3];                        // 0x00
};
struct Item_14051D760
{
    unsigned int n00;                       // 0x00
    Names_14051D760 tNames;                         // 0x08

    __forceinline Item_14051D760() : n00(0), tNames() {}
};
void sub_000000014051ED10(Item_14051D760* pFirst, Item_14051D760* pLast, Item_14051D760* pTo);   // 0x000000014051ED10
// iblis: differs the same function, seen through the types this unit names
void sub_000000014051E4F0(Item_14051D760* pFirst, Item_14051D760* pLast);   // 0x000000014051E4F0
// iblis: differs the same function, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_14051D760
{
    Item_14051D760* pFirst;                           // 0x00
    Item_14051D760* pAssign;                          // 0x08
    Item_14051D760* pLast;                            // 0x10
};

struct Vector_14051E800
{
    Item_14051D760* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_14051D760* const pNew = static_cast<Item_14051D760*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Item_14051D760), 16));
            sub_000000014051ED10(pData, pData + nSize, pNew);
            sub_000000014051E4F0(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Gap_14051D760 InsertGap(Item_14051D760* pWhere);   // 0x000000014051E800
    Item_14051D760* Place(const unsigned int& nKey);
};

// 0x000000014051D760
Item_14051D760* Vector_14051E800::Place(const unsigned int& nKey)
{
    Item_14051D760* pLower = pData;
    Item_14051D760* const pEnd = pData + nSize;
    Item_14051D760* pLast = pLower + nSize;
    while (pLower != pLast)
    {
        Item_14051D760* pMiddle = pLower + (pLast - pLower) / 2;
        if (pMiddle->n00 < nKey)
            pLower = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    if (pLower == pEnd)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Item_14051D760* const pNew = pData + nSize;
        new (pNew) Item_14051D760();
        ++nSize;
        return pNew;
    }
    if (nKey >= pLower->n00)
        return pLower;
    const long long nAt = pLower - pData;
    const Gap_14051D760 tGap = InsertGap(pLower);
    Item_14051D760* const pLive = tGap.pFirst;
    Item_14051D760* const pRaw = tGap.pAssign;
    if (pLive == pRaw)
        new (pRaw) Item_14051D760();
    else
        *pLive = Item_14051D760();
    return pData + nAt;
}
