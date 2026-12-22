// iblis: std:c++17
// makes room for at least this many elements, moving them into new storage
#include <new>
struct IMemory_140993320
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140993320
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140993320* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140993320* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Triple_140993320
{
    float x;
    float y;
    float z;
};
struct List_140993320
{
    void* pFirst;                           // 0x00
    void* pLast;                            // 0x08
    void* pEnd;                             // 0x10

};
struct Shape_140993320
{
    List_140993320 tList;                           // 0x00
    Triple_140993320 tCorner;                       // 0x18

    __forceinline Shape_140993320(Shape_140993320&& t)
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
struct Table_140993320
{
    void* pItems;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nRoom;               // 0x10

    void sub_0000000140980C50(Table_140993320* pOther);   // 0x0000000140980C50
    __forceinline Table_140993320() : pItems(nullptr), nCount(0), nRoom(0) {}
    __forceinline Table_140993320(Table_140993320&& t) : pItems(nullptr), nCount(0), nRoom(0) { sub_0000000140980C50(&t); }
};
struct Set_140993320
{
    unsigned long long nKind;               // 0x00
    void* a08[4];                           // 0x08

    __forceinline Set_140993320() : nKind(1) {}
    __forceinline Set_140993320(Set_140993320&&) : nKind(1) {}
};
struct Item_140993320
{
    void* pOwner;                           // 0x00
    Shape_140993320 tShape;                         // 0x08
    Table_140993320 tFirst;                         // 0x30
    Table_140993320 tSecond;                        // 0x48
    Triple_140993320 t60;                           // 0x60
    bool b6C;                               // 0x6C
    bool b6D;                               // 0x6D
    int n70;                                // 0x70
    int n74;                                // 0x74
    int n78;                                // 0x78
    Set_140993320 tSet;                             // 0x80
    bool bA8;                               // 0xA8

    Item_140993320(Item_140993320&& t) : pOwner(t.pOwner), tShape(static_cast<Shape_140993320&&>(t.tShape)), tFirst(static_cast<Table_140993320&&>(t.tFirst)), tSecond(static_cast<Table_140993320&&>(t.tSecond)),
        t60(t.t60), b6C(t.b6C), b6D(t.b6D), n70(t.n70), n74(t.n74), n78(t.n78), tSet(static_cast<Set_140993320&&>(t.tSet)), bA8(t.bA8)
    {
        t.pOwner = nullptr;
    }
    void sub_0000000140855A40();   // 0x0000000140855A40
    __forceinline ~Item_140993320() { sub_0000000140855A40(); }
};

struct Vector_140993320
{
    Item_140993320* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140993320* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_140993320*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140993320**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_140993320* p, Item_140993320* pEnd, Item_140993320* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140993320(static_cast<Item_140993320&&>(*p));
    }
    static __forceinline void DestroyRange(Item_140993320* p, Item_140993320* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_140993320();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140993320* const pNew = static_cast<Item_140993320*>(Allocate(nNew * sizeof(Item_140993320), 16));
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
    void Room(unsigned long long nWanted);
};

// 0x0000000140993320
void Vector_140993320::Room(unsigned long long nWanted)
{
    Reserve(nWanted);
}
