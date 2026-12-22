// iblis: std:c++17
// adds an empty element at the end
#include <new>
struct IMemory_140C77D30
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140C77D30
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140C77D30* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140C77D30* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct String_1408E7980
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aText[0x11];                       // 0x18

    __forceinline String_1408E7980()
    {
        nLength = 0;
        pText = aText;
        *pText = 0;
        nRoom = 16;
        bBorrowed = 1;
    }
    String_1408E7980(String_1408E7980&& other);   // 0x00000001408E7980
    __forceinline ~String_1408E7980()
    {
        if (!bBorrowed)
        {
            void* const pOld = pText;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct Item_140C77D30
{
    void* p00;                              // 0x00
    String_1408E7980 tFrom;                 // 0x08
    String_1408E7980 tTo;                   // 0x38
};

struct Vector_140C77D30
{
    Item_140C77D30* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140C77D30* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_140C77D30*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140C77D30**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_140C77D30* p, Item_140C77D30* pEnd, Item_140C77D30* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Item_140C77D30(static_cast<Item_140C77D30&&>(*p));
    }
    static __forceinline void DestroyRange(Item_140C77D30* p, Item_140C77D30* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_140C77D30();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            const unsigned long long nNew = nCapacity + (nCapacity + nCapacity / 2 >= nWanted ? nCapacity / 2 : nWanted - nCapacity);
            nCapacity = nNew;
            Item_140C77D30* const pNew = static_cast<Item_140C77D30*>(Allocate(nNew * sizeof(Item_140C77D30), 8));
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
    Item_140C77D30* Add();
};

// 0x0000000140C77D30
Item_140C77D30* Vector_140C77D30::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_140C77D30* const pTo = pData + nSize;
    new (pTo) Item_140C77D30();
    ++nSize;
    return pTo;
}
