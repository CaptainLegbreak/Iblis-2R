// iblis: std:c++17
// adds an empty element at the end and gives it back
#include <new>
struct IMemory_140C57D30
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140C57D30
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140C57D30* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140C57D30* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct String_1407B9370
{
    char* pData;                            // 0x00
    __int64 nSize;                          // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aLocal[0x38];                      // 0x18

    __forceinline String_1407B9370()
    {
        nSize = 0;
        pData = aLocal;
        nRoom = 0x31;
        bBorrowed = 1;
    }
    String_1407B9370(String_1407B9370&& other);   // 0x00000001407B9370
    __forceinline ~String_1407B9370()
    {
        if (!bBorrowed)
        {
            void* const pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct Object_140C0DD90;
struct Object_14008D240;
Object_140C0DD90* sub_0000000140C0DD90(Object_140C0DD90* pThis, const Object_140C0DD90* pOther);   // 0x0000000140C0DD90
void sub_000000014008D240(Object_14008D240* pThis);   // 0x000000014008D240

// A string with room for 15 characters in itself.
struct Text_140C57D30
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aLocal[0x10];                      // 0x18

    __forceinline void Clear()
    {
        nSize = 0;
        pData = aLocal;
        nRoom = 15;
        bBorrowed = 1;
        *pData = 0;
    }
};
template <int N> struct Optional_140C57D30
{
    char aValue[N];
    bool bSet;
};
// The element's second part, moved and freed by its own functions.
struct Tail_140C57D30
{
    int n00;                                // 0x000
    int n04;                                // 0x004
    Text_140C57D30 tFirst;                  // 0x008
    alignas(8) Optional_140C57D30<0x28> tSecond;       // 0x030
    alignas(8) Optional_140C57D30<8> tCount;           // 0x060
    alignas(8) Optional_140C57D30<0x120> tBlock;       // 0x070
    alignas(8) Optional_140C57D30<4> tIndex;           // 0x198

    __forceinline Tail_140C57D30()
    {
        n00 = 0;
        n04 = 0;
        tFirst.Clear();
        tSecond.bSet = false;
        tCount.bSet = false;
        tBlock.bSet = false;
        tIndex.bSet = false;
    }
    __forceinline Tail_140C57D30(Tail_140C57D30&& tOther)
    {
        sub_0000000140C0DD90(reinterpret_cast<Object_140C0DD90*>(this), reinterpret_cast<const Object_140C0DD90*>(&tOther));
    }
    __forceinline ~Tail_140C57D30() { sub_000000014008D240(reinterpret_cast<Object_14008D240*>(this)); }
};
struct Item_140C57D30
{
    String_1407B9370 tText;                 // 0x00
    Tail_140C57D30 tTail;                   // 0x50
    __int64 n1F0;                           // 0x1F0
};

struct Vector_140C57D30
{
    Item_140C57D30* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140C57D30* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_140C57D30*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140C57D30**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_140C57D30* p, Item_140C57D30* pEnd, Item_140C57D30* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Item_140C57D30(static_cast<Item_140C57D30&&>(*p));
    }
    static __forceinline void DestroyRange(Item_140C57D30* p, Item_140C57D30* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_140C57D30();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140C57D30* const pNew = static_cast<Item_140C57D30*>(Allocate(nNew * sizeof(Item_140C57D30), 8));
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
    Item_140C57D30* Add();
};

// 0x0000000140C57D30
Item_140C57D30* Vector_140C57D30::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_140C57D30* const pTo = pData + nSize;
    new (pTo) Item_140C57D30();
    ++nSize;
    return pTo;
}
