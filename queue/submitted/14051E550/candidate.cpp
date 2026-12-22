// iblis: std:c++17
// adds an empty element at the end
#include <new>
struct IMemory_14051E550
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_14051E550
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_14051E550* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_14051E550* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Text_14051E550
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aText[0x20];                       // 0x18

    __forceinline Text_14051E550()
    {
        nLength = 0;
        pText = aText;
        nRoom = 15;
        bBorrowed = 1;
        *pText = 0;
        nRoom = 31;
    }
    void sub_0000000140237940(Text_14051E550* pOther);   // 0x0000000140237940
    __forceinline Text_14051E550(Text_14051E550&& t)
    {
        sub_0000000140237940(&t);
    }
    __forceinline ~Text_14051E550()
    {
        if (!bBorrowed)
        {
            void* const pOld = pText;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct Item_14051E550
{
    int n00 = 0;                            // 0x00
    Text_14051E550 tText;                           // 0x08

    Item_14051E550() {}
    Item_14051E550(Item_14051E550&& t) : n00(t.n00), tText(static_cast<Text_14051E550&&>(t.tText)) {}
};

struct Vector_14051E550
{
    Item_14051E550* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_14051E550* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_14051E550*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_14051E550**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_14051E550* p, Item_14051E550* pEnd, Item_14051E550* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_14051E550(static_cast<Item_14051E550&&>(*p));
    }
    static __forceinline void DestroyRange(Item_14051E550* p, Item_14051E550* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_14051E550();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_14051E550* const pNew = static_cast<Item_14051E550*>(Allocate(nNew * sizeof(Item_14051E550), 16));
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
    Item_14051E550* Add();
};

// 0x000000014051E550
Item_14051E550* Vector_14051E550::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_14051E550* const pTo = pData + nSize;
    new (pTo) Item_14051E550();
    ++nSize;
    return pTo;
}
