// iblis: std:c++17
// 0x000000014068FA40  move the pending objects into the ordered list, keeping it sorted by order
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include <new>
struct IMemory_140690080
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140690080
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140690080* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140690080* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Pool_140690080
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern Pool_140690080* g_0000000141A87F18;   // 0x0000000141A87F18
// iblis: differs the same global, seen through the types this unit names
struct Object_140690080
{
    virtual void Destroy(unsigned int nFlags);
    char unk0x08[0x80];
    int nOrder;                                     // 0x88
};
struct Item_140690080
{
    Object_140690080* pObject;                      // 0x00

    __forceinline Item_140690080(Item_140690080&& t) : pObject(t.Release()) {}
    __forceinline Item_140690080(Object_140690080* p) : pObject(p) {}
    __forceinline Object_140690080* Release() { Object_140690080* const p = pObject; pObject = nullptr; return p; }
    __forceinline void Reset(Object_140690080* pNew)
    {
        Object_140690080* const pOld = pObject;
        pObject = pNew;
        if (pOld)
        {
            pOld->Destroy(0);
            reinterpret_cast<Pool_140690080*>(&g_0000000141A87F18)->Free(pOld);
        }
    }
    __forceinline Item_140690080& operator=(Item_140690080&& t) { Reset(t.Release()); return *this; }
};
void sub_00000001406683D0(Item_140690080* pFirst, Item_140690080* pLast);   // 0x00000001406683D0
// iblis: differs the same function, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140690080
{
    Item_140690080* pFirst;                           // 0x00
    Item_140690080* pAssign;                          // 0x08
    Item_140690080* pLast;                            // 0x10
};

struct Vector_140690080
{
    Item_140690080* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140690080* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_140690080*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140690080**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline Item_140690080* CopyRange(Item_140690080* p, Item_140690080* pEnd, Item_140690080* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140690080(static_cast<Item_140690080&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Item_140690080* const& pA, Item_140690080* const& pB, Item_140690080* const& pC)
    {
        Item_140690080* const pFirst = pA;
        Item_140690080* pLast = pB;
        Item_140690080* pTo = pC;
        while (pLast != pFirst)
            *--pTo = static_cast<Item_140690080&&>(*--pLast);
    }
    Gap_140690080 InsertGap(Item_140690080* pWhere);   // 0x0000000140690080
};

struct Panel_140065CCD0;
void sub_000000014065CCD0(void*, bool);   // 0x000000014065CCD0
struct UI
{
    char unk0x00[0xD0];
    Panel_140065CCD0* group;                     // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Owner_14068FA40
{
    char unk0x00[0x58];
    Vector_140690080 tItems;                        // 0x58
    char unk0x70[0x18];
    Object_140690080** ppPending;                   // 0x88
    unsigned long long nPending;                    // 0x90

    bool Empty() const { return nPending == 0; }
    void sub_000000014068FA40();
};

// 0x000000014068FA40
void Owner_14068FA40::sub_000000014068FA40()
{
    for (Object_140690080** pp = ppPending, **ppEnd = ppPending + nPending; pp != ppEnd; ++pp)
    {
        Object_140690080* pObject = *pp;
        Item_140690080* pFirst = tItems.pData;
        Item_140690080* pLast = tItems.pData + tItems.nSize;
        // non-original: a use that leaves no code; it only weighs the value for the register allocator
        {
            void* pNone;
            if (nPending)
                pNone = 0;
            else
                pNone = (void*)(nPending);
            if (pNone) { _ReadWriteBarrier(); }
        }
        while (pFirst != pLast)
        {
            Item_140690080* pMid = pFirst + (pLast - pFirst) / 2;
            if (!(pObject->nOrder < pMid->pObject->nOrder))
                pFirst = pMid + 1;
            else
                pLast = pMid;

        }
        Gap_140690080 tGap = tItems.InsertGap(pFirst);
        if (tGap.pFirst == tGap.pAssign)
            tGap.pAssign->pObject = pObject;
        else
            tGap.pFirst->Reset(pObject);
    }
    if (nPending)
    {
        sub_000000014065CCD0(g_0000000141EF6910->group, true);
    }
    nPending = 0;
}
