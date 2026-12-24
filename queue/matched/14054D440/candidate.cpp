// iblis: std:c++17
// appends a copy of an element, which may be one of the vector's own
#include <new>
struct IMemory_14054D440
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_14054D440* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct String_14025D300
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aText[0xA0];                       // 0x18

    __forceinline String_14025D300()
    {
        nLength = 0;
        pText = aText;
        *reinterpret_cast<unsigned long long*>(&pText + 2) = 0x800000000000009A;
        aText[0] = 0;
    }
    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
    __forceinline ~String_14025D300()
    {
        if (!bBorrowed)
        {
            void* const pOld = pText;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Triple_14054D440
{
    float x;
    float y;
    float z;
};
struct Pair_14054D440
{
    float x;
    float y;
};
struct IntPair_14054D440
{
    int x;
    int y;
};
struct Frame_14054D440
{
    float a[4][4];
};
struct Owner_14054D440
{
    void* pObject;                          // 0x00

    __forceinline Owner_14054D440(Owner_14054D440&& t) : pObject(t.pObject) { t.pObject = nullptr; }
};
struct Item_14054D440
{
    Owner_14054D440 tOwner;                         // 0x00
    int n08;                                // 0x08
    IntPair_14054D440 t0C;                          // 0x0C
    String_14025D300 tText;                 // 0x18
    Frame_14054D440 tFrame;                         // 0xD0
    bool b110;                              // 0x110
    Triple_14054D440 t114;                          // 0x114
    Triple_14054D440 t120;                          // 0x120

    Item_14054D440(const Item_14054D440& t);   // 0x0000000140528DA0
    Item_14054D440(Item_14054D440&& t) = default;
};
void sub_00000001404D98D0(Item_14054D440* pFirst, Item_14054D440* pLast);   // 0x00000001404D98D0
// iblis: differs the same function, seen through the types this unit names

struct Vector_14054D440
{
    Item_14054D440* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_14054D440& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Item_14054D440* p, Item_14054D440* pEnd, Item_14054D440* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_14054D440(static_cast<Item_14054D440&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_14054D440* const pNew = static_cast<Item_14054D440*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Item_14054D440), 16));
            MoveRange(pData, pData + nSize, pNew);
            sub_00000001404D98D0(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Item_14054D440& tValue);
};

// 0x000000014054D440
void Vector_14054D440::PushBack(const Item_14054D440& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_14054D440* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Item_14054D440(pData[nIndex]);
    else
        new (pTo) Item_14054D440(tValue);
    ++nSize;
}
