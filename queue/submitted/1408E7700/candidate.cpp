// iblis: std:c++17
// appends a copy of an element, which may be one of the vector's own
#include <new>
struct IMemory_1408E7700
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1408E7700* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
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
    void sub_0000000140111C30(const String_1402A5050* pFrom);   // 0x0000000140111C30
    __forceinline String_1402A5050(const String_1402A5050& t) { sub_0000000140111C30(&t); }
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
struct Triple_1408E7700
{
    float x;
    float y;
    float z;
};
struct Pair_1408E7700
{
    float x;
    float y;
};
struct Five_1408E7700
{
    float a[5];
};
struct Box2_1408E7700
{
    Pair_1408E7700 a;
    Pair_1408E7700 b;
};
struct Box3_1408E7700
{
    Pair_1408E7700 a;
    Pair_1408E7700 b;
    float c;
};
struct Item_1408E7700
{
    String_1402A5050 tText;                 // 0x00
    int nB8;                                // 0xB8
    Pair_1408E7700 tBC;                             // 0xBC
    Pair_1408E7700 tC4;                             // 0xC4
    float rCC;                              // 0xCC
};

struct Vector_1408E7700
{
    Item_1408E7700* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_1408E7700& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Item_1408E7700* p, Item_1408E7700* pEnd, Item_1408E7700* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1408E7700(static_cast<Item_1408E7700&&>(*p));
    }
    static __forceinline void DestroyRange(Item_1408E7700* p, Item_1408E7700* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_1408E7700();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1408E7700* const pNew = static_cast<Item_1408E7700*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Item_1408E7700), 16));
            MoveRange(pData, pData + nSize, pNew);
            DestroyRange(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Item_1408E7700& tValue);
};

// 0x00000001408E7700
void Vector_1408E7700::PushBack(const Item_1408E7700& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1408E7700* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Item_1408E7700(pData[nIndex]);
    else
        new (pTo) Item_1408E7700(tValue);
    ++nSize;
}
