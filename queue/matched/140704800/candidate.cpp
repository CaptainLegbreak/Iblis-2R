// iblis: std:c++17
// adds an empty element at the end and gives it back
#include <new>
struct IMemory_140704800
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140704800
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140704800* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140704800* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct String_1402A5050
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aText[0xA0];                       // 0x18

    __forceinline String_1402A5050()
    {
        nLength = 0;
        pText = aText;
        *pText = 0;
        nRoom = 154;
        bBorrowed = 1;
    }
    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
    __forceinline ~String_1402A5050()
    {
        if (!bBorrowed)
        {
            void* const pOld = pText;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct Item_140704800
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    String_1402A5050 tText;                 // 0x08
};

struct Vector_140704800
{
    Item_140704800* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140704800* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_140704800*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140704800**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_140704800* p, Item_140704800* pEnd, Item_140704800* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Item_140704800(static_cast<Item_140704800&&>(*p));
    }
    static __forceinline void DestroyRange(Item_140704800* p, Item_140704800* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_140704800();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140704800* const pNew = static_cast<Item_140704800*>(Allocate(nNew * sizeof(Item_140704800), 16));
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
    Item_140704800* Add();
};

// 0x0000000140704800
Item_140704800* Vector_140704800::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_140704800* const pTo = pData + nSize;
    new (pTo) Item_140704800();
    ++nSize;
    return pTo;
}
