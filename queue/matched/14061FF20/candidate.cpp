// iblis: std:c++17
// 0x000000014061FF20  move the pending objects into the ordered list, keeping it sorted by order
#include <new>
struct IMemory_140620560
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140620560
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140620560* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140620560* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Pool_140620560
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern Pool_140620560* g_0000000141998D18;   // 0x0000000141998D18
// iblis: differs the same global, seen through the types this unit names
struct Object_140620560
{
    virtual void Destroy(unsigned int nFlags);
    char unk0x08[0x80];
    int nOrder;                                     // 0x88
};
struct Item_140620560
{
    Object_140620560* pObject;                      // 0x00

    __forceinline Item_140620560(Item_140620560&& t) : pObject(t.Release()) {}
    __forceinline Item_140620560(Object_140620560* p) : pObject(p) {}
    __forceinline Object_140620560* Release() { Object_140620560* const p = pObject; pObject = nullptr; return p; }
    __forceinline void Reset(Object_140620560* pNew)
    {
        Object_140620560* const pOld = pObject;
        pObject = pNew;
        if (pOld)
        {
            pOld->Destroy(0);
            reinterpret_cast<Pool_140620560*>(&g_0000000141998D18)->Free(pOld);
        }
    }
    __forceinline Item_140620560& operator=(Item_140620560&& t) { Reset(t.Release()); return *this; }
};
void sub_00000001405F8A90(Item_140620560* pFirst, Item_140620560* pLast);   // 0x00000001405F8A90
// iblis: differs the same function, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140620560
{
    Item_140620560* pFirst;                           // 0x00
    Item_140620560* pAssign;                          // 0x08
    Item_140620560* pLast;                            // 0x10
};

struct Vector_140620560
{
    Item_140620560* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140620560* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_140620560*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140620560**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline Item_140620560* CopyRange(Item_140620560* p, Item_140620560* pEnd, Item_140620560* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140620560(static_cast<Item_140620560&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Item_140620560* const& pA, Item_140620560* const& pB, Item_140620560* const& pC)
    {
        Item_140620560* const pFirst = pA;
        Item_140620560* pLast = pB;
        Item_140620560* pTo = pC;
        while (pLast != pFirst)
            *--pTo = static_cast<Item_140620560&&>(*--pLast);
    }
    Gap_140620560 InsertGap(Item_140620560* pWhere);   // 0x0000000140620560
};

struct Panel_140065CCD0;
void sub_00000001405ED370(void*, bool);   // 0x00000001405ED370
struct UI
{
    char unk0x00[0xD0];
    Panel_140065CCD0* group;                     // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Owner_14061FF20
{
    char unk0x00[0x58];
    Vector_140620560 tItems;                        // 0x58
    char unk0x70[0x18];
    Object_140620560** ppPending;                   // 0x88
    unsigned long long nPending;                    // 0x90

    bool Empty() const { return nPending == 0; }
    void sub_000000014061FF20();
};

// 0x000000014061FF20
void Owner_14061FF20::sub_000000014061FF20()
{
    for (Object_140620560** pp = ppPending, **ppEnd = ppPending + nPending; pp != ppEnd; ++pp)
    {
        Object_140620560* pObject = *pp;
        Item_140620560* pFirst = tItems.pData;
        Item_140620560* pLast = tItems.pData + tItems.nSize;
        // non-original: a use that leaves no code; it only weighs the value for the register allocator
        {
            void* pNone;
            if (nPending)
                pNone = 0;
            else
                pNone = (void*)(nPending);
            if (pNone) { for (int nOnce = 1; nOnce; --nOnce) {} }
        }
        while (pFirst != pLast)
        {
            Item_140620560* pMid = pFirst + (pLast - pFirst) / 2;
            if (!(pObject->nOrder < pMid->pObject->nOrder))
                pFirst = pMid + 1;
            else
                pLast = pMid;

        }
        Gap_140620560 tGap = tItems.InsertGap(pFirst);
        if (tGap.pFirst == tGap.pAssign)
            tGap.pAssign->pObject = pObject;
        else
            tGap.pFirst->Reset(pObject);
    }
    if (nPending)
    {
        sub_00000001405ED370(g_0000000141E076A8->group, true);
    }
    nPending = 0;
}
