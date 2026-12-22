// iblis: std:c++17
// adds an empty element at the end and gives it back
#include <new>
struct IMemory_1406C5010
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1406C5010
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1406C5010* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1406C5010* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct View_1406C5010
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};
struct String_000000014005D060
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aText[0x10];                       // 0x18

    __forceinline String_000000014005D060()
    {
        nLength = 0;
        pText = aText;
        *reinterpret_cast<unsigned long long*>(&pText + 2) = 0x800000000000000F;
        aText[0] = 0;
    }
    void sub_000000014005CDA0(const char* pFrom, unsigned long long nCount);   // 0x000000014005CDA0
    __forceinline String_000000014005D060(const View_1406C5010& t) { sub_000000014005CDA0(t.pText, t.nLength); }
    __forceinline String_000000014005D060(const String_000000014005D060& t) { sub_000000014005CDA0(t.pText, t.nLength); }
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
struct Item_1406C5010
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    String_000000014005D060 tText;          // 0x10

    Item_1406C5010(Item_1406C5010&& t) = default;
    __forceinline Item_1406C5010(int a, int b, int c, String_000000014005D060 t) : n00(a), n04(b), n08(c), tText(t) {}
};

struct Vector_1406C5010
{
    Item_1406C5010* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1406C5010* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_1406C5010*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1406C5010**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_1406C5010* p, Item_1406C5010* pEnd, Item_1406C5010* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1406C5010(static_cast<Item_1406C5010&&>(*p));
    }
    static __forceinline void DestroyRange(Item_1406C5010* p, Item_1406C5010* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_1406C5010();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1406C5010* const pNew = static_cast<Item_1406C5010*>(Allocate(nNew * sizeof(Item_1406C5010), 16));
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
    Item_1406C5010* Add(const int& a, const int& b, const int& c, const View_1406C5010& tName);
};

// 0x00000001406C5010
Item_1406C5010* Vector_1406C5010::Add(const int& a, const int& b, const int& c, const View_1406C5010& tName)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1406C5010* const pTo = pData + nSize;
    new (pTo) Item_1406C5010(a, b, c, tName);
    ++nSize;
    return pTo;
}
