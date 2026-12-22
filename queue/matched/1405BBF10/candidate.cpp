// iblis: std:c++17
// appends a copy of an element, which may be one of the vector's own
#include <new>
struct IMemory_1405BBF10
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1405BBF10* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct String_1402A5050
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aText[0xA0];                       // 0x18

    __forceinline String_1402A5050()
    {
        nLength = 0;
        pText = aText;
        *reinterpret_cast<unsigned long long*>(&pText + 2) = 0x800000000000009A;
        aText[0] = 0;
    }
    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
    __forceinline ~String_1402A5050()
    {
        if (!bBorrowed)
        {
            void* const pOld = pText;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct Triple_1405BBF10
{
    float x;
    float y;
    float z;
};
struct Pair_1405BBF10
{
    float x;
    float y;
};
struct IntPair_1405BBF10
{
    int x;
    int y;
};
struct Frame_1405BBF10
{
    float a[4][4];
};
struct Owner_1405BBF10
{
    void* pObject;                          // 0x00

    __forceinline Owner_1405BBF10(Owner_1405BBF10&& t) : pObject(t.pObject) { t.pObject = nullptr; }
};
struct Item_1405BBF10
{
    Owner_1405BBF10 tOwner;                         // 0x00
    int n08;                                // 0x08
    IntPair_1405BBF10 t0C;                          // 0x0C
    String_1402A5050 tText;                 // 0x18
    Frame_1405BBF10 tFrame;                         // 0xD0
    bool b110;                              // 0x110
    Triple_1405BBF10 t114;                          // 0x114
    Triple_1405BBF10 t120;                          // 0x120

    Item_1405BBF10(const Item_1405BBF10& t);   // 0x00000001405976D0
    Item_1405BBF10(Item_1405BBF10&& t) = default;
};
void sub_0000000140548120(Item_1405BBF10* pFirst, Item_1405BBF10* pLast);   // 0x0000000140548120
// iblis: differs the same function, seen through the types this unit names

struct Vector_1405BBF10
{
    Item_1405BBF10* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_1405BBF10& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Item_1405BBF10* p, Item_1405BBF10* pEnd, Item_1405BBF10* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1405BBF10(static_cast<Item_1405BBF10&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1405BBF10* const pNew = static_cast<Item_1405BBF10*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Item_1405BBF10), 16));
            MoveRange(pData, pData + nSize, pNew);
            sub_0000000140548120(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Item_1405BBF10& tValue);
};

// 0x00000001405BBF10
void Vector_1405BBF10::PushBack(const Item_1405BBF10& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1405BBF10* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Item_1405BBF10(pData[nIndex]);
    else
        new (pTo) Item_1405BBF10(tValue);
    ++nSize;
}
