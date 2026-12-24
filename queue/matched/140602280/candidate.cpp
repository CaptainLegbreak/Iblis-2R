// iblis: std:c++17
// appends a copy of an element, which may be one of the vector's own
#include <new>
struct IMemory_140602280
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_140602280* sub_0000000140B3AC60();   // 0x0000000140B3AC60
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
struct Item_140602280
{
    void* p00;                              // 0x00
    int n08;                                // 0x08
    String_000000014005D040 tName;                         // 0x10
    void* p38;                              // 0x38
};

struct Vector_140602280
{
    Item_140602280* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_140602280& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void DestroyRange(Item_140602280* p, Item_140602280* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_140602280();
    }
    static __forceinline void MoveRange(Item_140602280* p, Item_140602280* pEnd, Item_140602280* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140602280(static_cast<Item_140602280&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140602280* const pNew = static_cast<Item_140602280*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Item_140602280), 16));
            Item_140602280* pTo = pNew;
            for (Item_140602280 *p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pTo)
                new (pTo) Item_140602280(static_cast<Item_140602280&&>(*p));
            for (Item_140602280 *pEnd = pData + nSize, *p = pData; p != pEnd; ++p)
                p->~Item_140602280();
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Item_140602280& tValue);
};

// 0x0000000140602280
void Vector_140602280::PushBack(const Item_140602280& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_140602280* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Item_140602280(pData[nIndex]);
    else
        new (pTo) Item_140602280(tValue);
    ++nSize;
}
