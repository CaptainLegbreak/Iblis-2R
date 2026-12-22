// Move assignment of an array: takes the other array's storage when that array owns it, else copies its elements.
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Allocator_14029C950;
struct AllocatorVtbl_14029C950
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Allocator_14029C950* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct Allocator_14029C950
{
    AllocatorVtbl_14029C950* pVtbl;
};
struct Element_14029C950
{
    unsigned int aWords[7];
};
struct Array_14029C950
{
    Element_14029C950* pData;                 // 0x00
    unsigned long long nSize;   // 0x08
    union
    {
        struct
        {
            unsigned long long nCapacity : 63; // 0x10
            unsigned long long bNotOwned : 1;
        };
        unsigned long long nCapacityWord;
    };
};

// 0x000000014029C950
void sub_000000014029C950(Array_14029C950* pThis, Array_14029C950* pOther)
{
    if (!pOther->bNotOwned)
    {
        pThis->pData = pOther->pData;
        pThis->bNotOwned = 0;
        pThis->nSize = pOther->nSize;
        pThis->nCapacity = pOther->nCapacity;
        pOther->pData = nullptr;
        pOther->nSize = 0;
        pOther->nCapacity = 0;
        return;
    }
    pThis->nSize = 0;
    struct WpFirst { Element_14029C950* v; } pFirst_; pFirst_.v = pOther->pData; Element_14029C950*& pFirst = pFirst_.v;
    struct { Element_14029C950* v; } pLastHeld; // non-original: a one-member struct decides the register
    pLastHeld.v = pFirst + pOther->nSize;
    unsigned long long nCount = pLastHeld.v - pFirst;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        Allocator_14029C950* pAllocator = (Allocator_14029C950*)sub_0000000140BB4BD0();
        void* (*pfnAllocate)(Allocator_14029C950*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
        pThis->pData = (Element_14029C950*)pfnAllocate(pAllocator, nCount * sizeof(Element_14029C950), 0x10);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    Element_14029C950* pDest = pThis->pData;
    for (; pFirst != pLastHeld.v; ++pFirst, ++pDest)
        *pDest = *pFirst;
    pThis->nSize = nCount;
}
