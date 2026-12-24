// iblis: std:c++17
// adds an empty element at the end and gives it back
#include <new>
struct IMemory_140694BB0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140694BB0
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140694BB0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140694BB0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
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
        *pText = 0;
        nRoom = 154;
        bBorrowed = 1;
    }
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
struct Item_140694BB0
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    String_14025D300 tText;                 // 0x08
};

struct Vector_140694BB0
{
    Item_140694BB0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140694BB0* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_140694BB0*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140694BB0**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_140694BB0* p, Item_140694BB0* pEnd, Item_140694BB0* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Item_140694BB0(static_cast<Item_140694BB0&&>(*p));
    }
    static __forceinline void DestroyRange(Item_140694BB0* p, Item_140694BB0* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_140694BB0();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140694BB0* const pNew = static_cast<Item_140694BB0*>(Allocate(nNew * sizeof(Item_140694BB0), 16));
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
    Item_140694BB0* Add();
};

// 0x0000000140694BB0
Item_140694BB0* Vector_140694BB0::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_140694BB0* const pTo = pData + nSize;
    new (pTo) Item_140694BB0();
    ++nSize;
    return pTo;
}
