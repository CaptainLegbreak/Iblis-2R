// iblis: std:c++17
// adds an empty element at the end and gives it back
#include <new>
struct IMemory_140655730
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140655730
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140655730* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140655730* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct View_140655730
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};
struct String_000000014005D040
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aText[0x10];                       // 0x18

    __forceinline String_000000014005D040()
    {
        nLength = 0;
        pText = aText;
        *reinterpret_cast<unsigned long long*>(&pText + 2) = 0x800000000000000F;
        aText[0] = 0;
    }
    void sub_000000014005CDB0(const char* pFrom, unsigned long long nCount);   // 0x000000014005CDB0
    __forceinline String_000000014005D040(const View_140655730& t) { sub_000000014005CDB0(t.pText, t.nLength); }
    __forceinline String_000000014005D040(const String_000000014005D040& t) { sub_000000014005CDB0(t.pText, t.nLength); }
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
struct Item_140655730
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    String_000000014005D040 tText;          // 0x10

    Item_140655730(Item_140655730&& t) = default;
    __forceinline Item_140655730(int a, int b, int c, String_000000014005D040 t) : n00(a), n04(b), n08(c), tText(t) {}
};

struct Vector_140655730
{
    Item_140655730* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140655730* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_140655730*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140655730**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_140655730* p, Item_140655730* pEnd, Item_140655730* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140655730(static_cast<Item_140655730&&>(*p));
    }
    static __forceinline void DestroyRange(Item_140655730* p, Item_140655730* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_140655730();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140655730* const pNew = static_cast<Item_140655730*>(Allocate(nNew * sizeof(Item_140655730), 16));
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
    Item_140655730* Add(const int& a, const int& b, const int& c, const View_140655730& tName);
};

// 0x0000000140655730
Item_140655730* Vector_140655730::Add(const int& a, const int& b, const int& c, const View_140655730& tName)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_140655730* const pTo = pData + nSize;
    new (pTo) Item_140655730(a, b, c, tName);
    ++nSize;
    return pTo;
}
