// iblis: std:c++17
// appends a copy of an element, which may be one of the vector's own
#include <new>
struct IMemory_140671B30
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_140671B30* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct String_000000014005D060
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aText[16];                         // 0x18

    void sub_000000014005CDA0(const char* pFrom, unsigned long long nCount);   // 0x000000014005CDA0
    __forceinline String_000000014005D060(const String_000000014005D060& other) { sub_000000014005CDA0(other.pText, other.nLength); }
    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
    __forceinline ~String_000000014005D060()
    {
        if (!bBorrowed)
        {
            void* const pOld = pText;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct Item_140671B30
{
    void* p00;                              // 0x00
    int n08;                                // 0x08
    String_000000014005D060 tName;                         // 0x10
    void* p38;                              // 0x38
};

struct Vector_140671B30
{
    Item_140671B30* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_140671B30& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void DestroyRange(Item_140671B30* p, Item_140671B30* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_140671B30();
    }
    static __forceinline void MoveRange(Item_140671B30* p, Item_140671B30* pEnd, Item_140671B30* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140671B30(static_cast<Item_140671B30&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140671B30* const pNew = static_cast<Item_140671B30*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Item_140671B30), 16));
            Item_140671B30* pTo = pNew;
            for (Item_140671B30 *p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pTo)
                new (pTo) Item_140671B30(static_cast<Item_140671B30&&>(*p));
            for (Item_140671B30 *pEnd = pData + nSize, *p = pData; p != pEnd; ++p)
                p->~Item_140671B30();
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Item_140671B30& tValue);
};

// 0x0000000140671B30
void Vector_140671B30::PushBack(const Item_140671B30& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_140671B30* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Item_140671B30(pData[nIndex]);
    else
        new (pTo) Item_140671B30(tValue);
    ++nSize;
}
