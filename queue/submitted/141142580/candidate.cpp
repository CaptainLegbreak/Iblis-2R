// iblis: std:c++17
// appends a copy of an element, which may be one of the vector's own
#include <new>
struct IMemory_141142580
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_141142580* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Text_141142580
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aText[0x10];                       // 0x18

    __forceinline Text_141142580()
    {
        nLength = 0;
        pText = aText;
        *reinterpret_cast<unsigned long long*>(&pText + 2) = 0x800000000000000F;
        aText[0] = 0;
    }
    void sub_000000014005CDA0(const char* pFrom, unsigned long long nCount);   // 0x000000014005CDA0
    __forceinline Text_141142580(const Text_141142580& t)
    {
        sub_000000014005CDA0(t.pText, t.nLength);
    }
    __forceinline ~Text_141142580()
    {
        if (!bBorrowed)
        {
            void* const pOld = pText;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct Item_141142580
{
    void* p00;                              // 0x00
    Text_141142580 tText;                           // 0x08
};

struct Vector_141142580
{
    Item_141142580* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_141142580& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Item_141142580* p, Item_141142580* pEnd, Item_141142580* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_141142580(*p);
    }
    static __forceinline void DestroyRange(Item_141142580* p, Item_141142580* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_141142580();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_141142580* const pNew = static_cast<Item_141142580*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Item_141142580), 16));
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
    void PushBack(const Item_141142580& tValue);
};

// 0x0000000141142580
void Vector_141142580::PushBack(const Item_141142580& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_141142580* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Item_141142580(pData[nIndex]);
    else
        new (pTo) Item_141142580(tValue);
    ++nSize;
}
