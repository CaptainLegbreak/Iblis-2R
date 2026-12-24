// iblis: std:c++17
// appends a copy of an element, which may be one of the vector's own
#include <new>
struct IMemory_1408762D0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1408762D0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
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
    void sub_00000001400F2880(const String_14025D300* pFrom);   // 0x00000001400F2880
    __forceinline String_14025D300(const String_14025D300& t) { sub_00000001400F2880(&t); }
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
struct Triple_1408762D0
{
    float x;
    float y;
    float z;
};
struct Pair_1408762D0
{
    float x;
    float y;
};
struct Five_1408762D0
{
    float a[5];
};
struct Box2_1408762D0
{
    Pair_1408762D0 a;
    Pair_1408762D0 b;
};
struct Box3_1408762D0
{
    Pair_1408762D0 a;
    Pair_1408762D0 b;
    float c;
};
struct Item_1408762D0
{
    String_14025D300 tText;                 // 0x00
    int nB8;                                // 0xB8
    Pair_1408762D0 tBC;                             // 0xBC
    Pair_1408762D0 tC4;                             // 0xC4
    float rCC;                              // 0xCC
};

struct Vector_1408762D0
{
    Item_1408762D0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_1408762D0& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Item_1408762D0* p, Item_1408762D0* pEnd, Item_1408762D0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1408762D0(static_cast<Item_1408762D0&&>(*p));
    }
    static __forceinline void DestroyRange(Item_1408762D0* p, Item_1408762D0* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_1408762D0();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1408762D0* const pNew = static_cast<Item_1408762D0*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Item_1408762D0), 16));
            MoveRange(pData, pData + nSize, pNew);
            DestroyRange(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Item_1408762D0& tValue);
};

// 0x00000001408762D0
void Vector_1408762D0::PushBack(const Item_1408762D0& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1408762D0* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Item_1408762D0(pData[nIndex]);
    else
        new (pTo) Item_1408762D0(tValue);
    ++nSize;
}
