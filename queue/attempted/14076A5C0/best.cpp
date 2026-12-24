#include <intrin.h>

// Inserts an item before index nIndex in a pointer array whose first part (up to nFixed) stays put: grows the
// block when it is full, moves the entries that carry a negative order up by one, and stores the object.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* p);
};
struct DefaultAllocator { const void* pVtbl; };
extern const char g_000000014169B820[];     // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator; // 0x0000000141E3F448
extern IAllocator* g_pAllocator;            // 0x0000000141E3F510

// iblis: differs the name this unit needs
inline IAllocator* GetAllocator_14076A7B0()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = (IAllocator*)&g_DefaultAllocator;
    }
    return g_pAllocator;
}
inline void* operator new[](unsigned long long nSize)
{
    IAllocator* pAllocator = GetAllocator_14076A7B0();
    if (!nSize)
        nSize = 1;
    return pAllocator->Allocate(nSize, 16);
}
inline void Free_14076A7B0(void* p)
{
    IAllocator* pAllocator = GetAllocator_14076A7B0();
    if (p)
        pAllocator->Free(p);
}

struct Item_14076A7B0
{
    char p00[0x10];
    int nOrder;                             // 0x10
};
struct List_14076A7B0
{
    char p00[0xA0];
    Item_14076A7B0** ppItems;               // 0xA0
    int nFixed;                             // 0xA8
    int nMoving;                            // 0xAC
    int nCapacity;                          // 0xB0

    bool InsertFixed(Item_14076A7B0* pItem, long long nIndex);
};

// 0x000000014076A5C0
bool List_14076A7B0::InsertFixed(Item_14076A7B0* pItem, long long nIndex)
{
    if (!pItem)
        return false;
    const int nInsert = pItem->nOrder;
    if (nInsert < 0)
        return false;
    const int nCount = nFixed + nMoving;
    int nNew = nCapacity;
    if (nNew < nCount)
        return false;
    if (nInsert != nFixed)
        return false;
    if (nCount >= nNew)
    {
        if (nNew <= 0)
            nNew = 0x800;
        else
            nNew = nNew * 2;
        Item_14076A7B0** ppNew = new Item_14076A7B0*[nNew];
        if (!ppNew)
            return false;
        Item_14076A7B0** pOut = ppNew;
        for (Item_14076A7B0** p = ppItems, **pEnd = p + nCount; p != pEnd; ++p, ++pOut)
            *pOut = *p;
        Free_14076A7B0(ppItems);
        ppItems = ppNew;
        nCapacity = nNew;
        
    }
    if (nMoving > 0)
    {
        Item_14076A7B0** pAt = ppItems + nFixed;
        if (!ppItems[nFixed] || ppItems[nFixed]->nOrder >= 0)
            return false;
        Item_14076A7B0** p = pAt + nMoving;
        if (p >= ppItems + nNew)
            return false;
        for (;;)
        {
            Item_14076A7B0** pPrev = p - 1;
            if ((*pPrev)->nOrder >= 0)
                return false;
            *p = *pPrev;
            p = pPrev;
            if (p == pAt)
                break;
        }
    }
    ppItems[nInsert] = pItem;
    ++nFixed;
    return true;
}
