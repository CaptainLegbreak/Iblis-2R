// iblis: std:c++17
// adds an empty element at the end
#include <new>
struct IMemory_140C77100
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140C77100
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140C77100* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140C77100* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct String_1404D4C60
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aText[0x3D];                       // 0x18

    __forceinline String_1404D4C60()
    {
        nLength = 0;
        pText = aText;
        aText[0] = 0;
        nRoom = 60;
        bBorrowed = 1;
    }
    String_1404D4C60(String_1404D4C60&& other);   // 0x00000001404D4C60
    __forceinline ~String_1404D4C60()
    {
        if (!bBorrowed)
        {
            void* const pOld = pText;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct Item_140C77100
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    String_1404D4C60 tText;                 // 0x08
    void* p60;                              // 0x60
    int n68;                                // 0x68
    void* p70;                              // 0x70
};

struct Vector_140C77100
{
    Item_140C77100* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140C77100* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_140C77100*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140C77100**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_140C77100* p, Item_140C77100* pEnd, Item_140C77100* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140C77100(static_cast<Item_140C77100&&>(*p));
    }
    static __forceinline void DestroyRange(Item_140C77100* p, Item_140C77100* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_140C77100();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140C77100* const pNew = static_cast<Item_140C77100*>(Allocate(nNew * sizeof(Item_140C77100), 8));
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
    Item_140C77100* Add();
};

// 0x0000000140C77100
Item_140C77100* Vector_140C77100::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_140C77100* const pTo = pData + nSize;
    new (pTo) Item_140C77100();
    ++nSize;
    return pTo;
}
