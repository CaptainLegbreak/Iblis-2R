// iblis: std:c++17
// makes room for at least this many elements, moving them into new storage
#include <new>
struct IMemory_140920750
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140920750
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140920750* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140920750* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Triple_140920750
{
    float x;
    float y;
    float z;
};
struct List_140920750
{
    void* pFirst;                           // 0x00
    void* pLast;                            // 0x08
    void* pEnd;                             // 0x10

};
struct Shape_140920750
{
    List_140920750 tList;                           // 0x00
    Triple_140920750 tCorner;                       // 0x18

    __forceinline Shape_140920750(Shape_140920750&& t)
    {
        tList.pFirst = nullptr;
        tList.pLast = nullptr;
        tList.pEnd = nullptr;
        tList.pFirst = t.tList.pFirst;
        tList.pLast = t.tList.pLast;
        tList.pEnd = t.tList.pEnd;
        tCorner = t.tCorner;
        t.tList.pFirst = nullptr;
        t.tList.pLast = nullptr;
        t.tList.pEnd = nullptr;
    }
};
struct Table_140920750
{
    void* pItems;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nRoom;               // 0x10

    void sub_000000014090E0B0(Table_140920750* pOther);   // 0x000000014090E0B0
    __forceinline Table_140920750() : pItems(nullptr), nCount(0), nRoom(0) {}
    __forceinline Table_140920750(Table_140920750&& t) : pItems(nullptr), nCount(0), nRoom(0) { sub_000000014090E0B0(&t); }
};
struct Set_140920750
{
    unsigned long long nKind;               // 0x00
    void* a08[4];                           // 0x08

    __forceinline Set_140920750() : nKind(1) {}
    __forceinline Set_140920750(Set_140920750&&) : nKind(1) {}
};
struct Item_140920750
{
    void* pOwner;                           // 0x00
    Shape_140920750 tShape;                         // 0x08
    Table_140920750 tFirst;                         // 0x30
    Table_140920750 tSecond;                        // 0x48
    Triple_140920750 t60;                           // 0x60
    bool b6C;                               // 0x6C
    bool b6D;                               // 0x6D
    int n70;                                // 0x70
    int n74;                                // 0x74
    int n78;                                // 0x78
    Set_140920750 tSet;                             // 0x80
    bool bA8;                               // 0xA8

    Item_140920750(Item_140920750&& t) : pOwner(t.pOwner), tShape(static_cast<Shape_140920750&&>(t.tShape)), tFirst(static_cast<Table_140920750&&>(t.tFirst)), tSecond(static_cast<Table_140920750&&>(t.tSecond)),
        t60(t.t60), b6C(t.b6C), b6D(t.b6D), n70(t.n70), n74(t.n74), n78(t.n78), tSet(static_cast<Set_140920750&&>(t.tSet)), bA8(t.bA8)
    {
        t.pOwner = nullptr;
    }
    void sub_00000001407E4890();   // 0x00000001407E4890
    __forceinline ~Item_140920750() { sub_00000001407E4890(); }
};

struct Vector_140920750
{
    Item_140920750* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140920750* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_140920750*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140920750**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_140920750* p, Item_140920750* pEnd, Item_140920750* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140920750(static_cast<Item_140920750&&>(*p));
    }
    static __forceinline void DestroyRange(Item_140920750* p, Item_140920750* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_140920750();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140920750* const pNew = static_cast<Item_140920750*>(Allocate(nNew * sizeof(Item_140920750), 16));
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
    void Room(unsigned long long nWanted);
};

// 0x0000000140920750
void Vector_140920750::Room(unsigned long long nWanted)
{
    Reserve(nWanted);
}
