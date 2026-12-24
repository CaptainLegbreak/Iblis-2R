// iblis: std:c++17
// appends a copy of an element, which may be one of the vector's own
#include <new>
struct IMemory_14086B0F0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_14086B0F0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct String_000000014005D040
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aText[16];                         // 0x18

    void sub_000000014005CDB0(const char* pFrom, unsigned long long nCount);   // 0x000000014005CDB0
    __forceinline String_000000014005D040(const String_000000014005D040& other) { sub_000000014005CDB0(other.pText, other.nLength); }
    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
    __forceinline ~String_000000014005D040()
    {
        if (!bBorrowed)
        {
            void* const pOld = pText;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Item_14086B0F0
{
    String_000000014005D040 tName;                         // 0x00
    bool b28;                               // 0x28
    bool b29;                               // 0x29

    __forceinline Item_14086B0F0(const Item_14086B0F0& t) : tName(t.tName), b28(t.b28), b29(t.b29) {}
    __forceinline Item_14086B0F0(Item_14086B0F0&& t) : tName(static_cast<String_000000014005D040&&>(t.tName)), b28(t.b28), b29(t.b29) {}
};

struct Vector_14086B0F0
{
    Item_14086B0F0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_14086B0F0& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void DestroyRange(Item_14086B0F0* p, Item_14086B0F0* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_14086B0F0();
    }
    static __forceinline void MoveRange(Item_14086B0F0* p, Item_14086B0F0* pEnd, Item_14086B0F0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_14086B0F0(static_cast<Item_14086B0F0&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_14086B0F0* const pNew = static_cast<Item_14086B0F0*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Item_14086B0F0), 16));
            Item_14086B0F0* pTo = pNew;
            for (Item_14086B0F0 *p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pTo)
                new (pTo) Item_14086B0F0(static_cast<Item_14086B0F0&&>(*p));
            for (Item_14086B0F0 *pEnd = pData + nSize, *p = pData; p != pEnd; ++p)
                p->~Item_14086B0F0();
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Item_14086B0F0& tValue);
};

// 0x000000014086B0F0
void Vector_14086B0F0::PushBack(const Item_14086B0F0& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_14086B0F0* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Item_14086B0F0(pData[nIndex]);
    else
        new (pTo) Item_14086B0F0(tValue);
    ++nSize;
}
