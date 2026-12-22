// iblis: std:c++17
// adds an empty element at the end
#include <new>
struct IMemory_1408FF370
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1408FF370
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1408FF370* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1408FF370* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct List_1408FF370
{
    void* pItems;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nRoom;               // 0x10, top bit: the room inside
    void* aRoom[1];                         // 0x18

    void Assign(List_1408FF370* pOther);   // 0x000000014024D5D0
    __forceinline List_1408FF370()
    {
        nCount = 0;
        pItems = aRoom;
        nRoom = 0x8000000000000001;
    }
    __forceinline List_1408FF370(List_1408FF370&& t) : List_1408FF370() { Assign(&t); }
};
struct String_1408FF8A0
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aText[0x60];                       // 0x18

    __forceinline String_1408FF8A0()
    {
        nLength = 0;
        pText = aText;
        nRoom = 15;
        bBorrowed = 1;
        *pText = 0;
        nRoom = 95;
    }
    String_1408FF8A0(String_1408FF8A0&& other);   // 0x00000001408FF8A0
    __forceinline ~String_1408FF8A0()
    {
        if (!bBorrowed)
        {
            void* const pOld = pText;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct Item_1408FF370
{
    int n00 = 0;                            // 0x00
    int n04 = 0;                            // 0x04
    int n08 = 0;                            // 0x08
    int n0C = 0;                            // 0x0C
    void* p10 = nullptr;                    // 0x10
    void* p18 = nullptr;                    // 0x18
    void* p20 = nullptr;                    // 0x20
    void* p28 = nullptr;                    // 0x28
    void* p30 = nullptr;                    // 0x30
    List_1408FF370 tList;                           // 0x38
    String_1408FF8A0 tText;                 // 0x58
};
void sub_00000001408FF5D0(Item_1408FF370* pFirst, Item_1408FF370* pLast);   // 0x00000001408FF5D0
// iblis: differs the same function, seen through the types this unit names

struct Vector_1408FF370
{
    Item_1408FF370* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1408FF370* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_1408FF370*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1408FF370**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_1408FF370* p, Item_1408FF370* pEnd, Item_1408FF370* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Item_1408FF370(static_cast<Item_1408FF370&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1408FF370* const pNew = static_cast<Item_1408FF370*>(Allocate(nNew * sizeof(Item_1408FF370), 16));
            MoveRange(pData, pData + nSize, pNew);
            sub_00000001408FF5D0(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Item_1408FF370* Add();
};

// 0x00000001408FF370
Item_1408FF370* Vector_1408FF370::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1408FF370* const pTo = pData + nSize;
    new (pTo) Item_1408FF370();
    ++nSize;
    return pTo;
}
