// iblis: std:c++17
// finds the element with this key in the sorted table, or adds one in its place
#include <new>
struct IMemory_1404AF430
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1404AF430* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct String_14007A040
{
    void* a00[7];                           // 0x00

    String_14007A040();   // 0x000000014007E430
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
    __forceinline String_14007A040& operator=(String_14007A040&& t) { MoveFrom(t); return *this; }
    ~String_14007A040();   // 0x000000014005FB00
};
struct Names_1404AF430
{
    String_14007A040 a00[3];                        // 0x00
};
struct Item_1404AF430
{
    unsigned int n00;                       // 0x00
    Names_1404AF430 tNames;                         // 0x08

    __forceinline Item_1404AF430() : n00(0), tNames() {}
};
void sub_00000001404B09E0(Item_1404AF430* pFirst, Item_1404AF430* pLast, Item_1404AF430* pTo);   // 0x00000001404B09E0
// iblis: differs the same function, seen through the types this unit names
void sub_00000001404B01C0(Item_1404AF430* pFirst, Item_1404AF430* pLast);   // 0x00000001404B01C0
// iblis: differs the same function, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1404AF430
{
    Item_1404AF430* pFirst;                           // 0x00
    Item_1404AF430* pAssign;                          // 0x08
    Item_1404AF430* pLast;                            // 0x10
};

struct Vector_1404B04D0
{
    Item_1404AF430* pData;                            // 0x00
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
            Item_1404AF430* const pNew = static_cast<Item_1404AF430*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Item_1404AF430), 16));
            sub_00000001404B09E0(pData, pData + nSize, pNew);
            sub_00000001404B01C0(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Gap_1404AF430 InsertGap(Item_1404AF430* pWhere);   // 0x00000001404B04D0
    Item_1404AF430* Place(const unsigned int& nKey);
};

// 0x00000001404AF430
Item_1404AF430* Vector_1404B04D0::Place(const unsigned int& nKey)
{
    Item_1404AF430* pLower = pData;
    Item_1404AF430* const pEnd = pData + nSize;
    Item_1404AF430* pLast = pLower + nSize;
    while (pLower != pLast)
    {
        Item_1404AF430* pMiddle = pLower + (pLast - pLower) / 2;
        if (pMiddle->n00 < nKey)
            pLower = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    if (pLower == pEnd)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Item_1404AF430* const pNew = pData + nSize;
        new (pNew) Item_1404AF430();
        ++nSize;
        return pNew;
    }
    if (nKey >= pLower->n00)
        return pLower;
    const long long nAt = pLower - pData;
    const Gap_1404AF430 tGap = InsertGap(pLower);
    Item_1404AF430* const pLive = tGap.pFirst;
    Item_1404AF430* const pRaw = tGap.pAssign;
    if (pLive == pRaw)
        new (pRaw) Item_1404AF430();
    else
        *pLive = Item_1404AF430();
    return pData + nAt;
}
