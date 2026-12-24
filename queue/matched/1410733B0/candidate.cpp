// iblis: std:c++17
// adds an empty element at the end
#include <new>
struct IMemory_1410733B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1410733B0
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1410733B0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1410733B0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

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
        nRoom = 15;
        bBorrowed = 1;
        *pText = 0;
    }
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
struct Item_1410733B0
{
    int n00 = 0;                            // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    String_000000014005D040 tText;          // 0x10
};

struct Vector_1410733B0
{
    Item_1410733B0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1410733B0* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_1410733B0*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1410733B0**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_1410733B0* p, Item_1410733B0* pEnd, Item_1410733B0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1410733B0(static_cast<Item_1410733B0&&>(*p));
    }
    static __forceinline void DestroyRange(Item_1410733B0* p, Item_1410733B0* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_1410733B0();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1410733B0* const pNew = static_cast<Item_1410733B0*>(Allocate(nNew * sizeof(Item_1410733B0), 16));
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
    Item_1410733B0* Add();
};

// 0x00000001410733B0
Item_1410733B0* Vector_1410733B0::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1410733B0* const pTo = pData + nSize;
    new (pTo) Item_1410733B0();
    ++nSize;
    return pTo;
}
