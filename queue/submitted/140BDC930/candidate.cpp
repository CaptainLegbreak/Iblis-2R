// iblis: std:c++17
// adds an empty element at the end and gives it back
#include <new>
struct IMemory_140BDC930
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140BDC930
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140BDC930* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140BDC930* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct String_1407496C0
{
    char* pData;                            // 0x00
    __int64 nSize;                          // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aLocal[0x38];                      // 0x18

    __forceinline String_1407496C0()
    {
        nSize = 0;
        pData = aLocal;
        nRoom = 0x31;
        bBorrowed = 1;
    }
    String_1407496C0(String_1407496C0&& other);   // 0x00000001407496C0
    __forceinline ~String_1407496C0()
    {
        if (!bBorrowed)
        {
            void* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Object_140B930C0;
struct Object_140483EF0;
Object_140B930C0* sub_0000000140B930C0(Object_140B930C0* pThis, const Object_140B930C0* pOther);   // 0x0000000140B930C0
void sub_0000000140483EF0(Object_140483EF0* pThis);   // 0x0000000140483EF0

// A string with room for 15 characters in itself.
struct Text_140BDC930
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
template <int N> struct Optional_140BDC930
{
    char aValue[N];
    bool bSet;
};
// The element's second part, moved and freed by its own functions.
struct Tail_140BDC930
{
    int n00;                                // 0x000
    int n04;                                // 0x004
    Text_140BDC930 tFirst;                  // 0x008
    alignas(8) Optional_140BDC930<0x28> tSecond;       // 0x030
    alignas(8) Optional_140BDC930<8> tCount;           // 0x060
    alignas(8) Optional_140BDC930<0x120> tBlock;       // 0x070
    alignas(8) Optional_140BDC930<4> tIndex;           // 0x198

    __forceinline Tail_140BDC930()
    {
        n00 = 0;
        n04 = 0;
        tFirst.Clear();
        tSecond.bSet = false;
        tCount.bSet = false;
        tBlock.bSet = false;
        tIndex.bSet = false;
    }
    __forceinline Tail_140BDC930(Tail_140BDC930&& tOther)
    {
        sub_0000000140B930C0(reinterpret_cast<Object_140B930C0*>(this), reinterpret_cast<const Object_140B930C0*>(&tOther));
    }
    __forceinline ~Tail_140BDC930() { sub_0000000140483EF0(reinterpret_cast<Object_140483EF0*>(this)); }
};
struct Item_140BDC930
{
    String_1407496C0 tText;                 // 0x00
    Tail_140BDC930 tTail;                   // 0x50
    __int64 n1F0;                           // 0x1F0
};

struct Vector_140BDC930
{
    Item_140BDC930* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140BDC930* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_140BDC930*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140BDC930**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_140BDC930* p, Item_140BDC930* pEnd, Item_140BDC930* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Item_140BDC930(static_cast<Item_140BDC930&&>(*p));
    }
    static __forceinline void DestroyRange(Item_140BDC930* p, Item_140BDC930* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_140BDC930();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140BDC930* const pNew = static_cast<Item_140BDC930*>(Allocate(nNew * sizeof(Item_140BDC930), 8));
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
    Item_140BDC930* Add();
};

// 0x0000000140BDC930
Item_140BDC930* Vector_140BDC930::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_140BDC930* const pTo = pData + nSize;
    new (pTo) Item_140BDC930();
    ++nSize;
    return pTo;
}
