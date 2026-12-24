// iblis: std:c++17
// adds an empty element at the end
#include <new>
struct IMemory_140BFBB70
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140BFBB70
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140BFBB70* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140BFBB70* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct String_140488540
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aText[0x3D];                       // 0x18

    __forceinline String_140488540()
    {
        nLength = 0;
        pText = aText;
        aText[0] = 0;
        nRoom = 60;
        bBorrowed = 1;
    }
    String_140488540(String_140488540&& other);   // 0x0000000140488540
    __forceinline ~String_140488540()
    {
        if (!bBorrowed)
        {
            void* const pOld = pText;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Item_140BFBB70
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    String_140488540 tText;                 // 0x08
    void* p60;                              // 0x60
    int n68;                                // 0x68
    void* p70;                              // 0x70
};

struct Vector_140BFBB70
{
    Item_140BFBB70* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140BFBB70* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_140BFBB70*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140BFBB70**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_140BFBB70* p, Item_140BFBB70* pEnd, Item_140BFBB70* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140BFBB70(static_cast<Item_140BFBB70&&>(*p));
    }
    static __forceinline void DestroyRange(Item_140BFBB70* p, Item_140BFBB70* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_140BFBB70();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140BFBB70* const pNew = static_cast<Item_140BFBB70*>(Allocate(nNew * sizeof(Item_140BFBB70), 8));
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
    Item_140BFBB70* Add();
};

// 0x0000000140BFBB70
Item_140BFBB70* Vector_140BFBB70::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_140BFBB70* const pTo = pData + nSize;
    new (pTo) Item_140BFBB70();
    ++nSize;
    return pTo;
}
