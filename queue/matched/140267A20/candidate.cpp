// Move assignment of an array: takes the other array's storage when that array owns it, else copies its elements.
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Allocator_140267A20;
struct AllocatorVtbl_140267A20
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Allocator_140267A20* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct Allocator_140267A20
{
    AllocatorVtbl_140267A20* pVtbl;
};
struct Element_140267A20
{
    unsigned long long aWords[24];
};
struct Array_140267A20
{
    Element_140267A20* pData;                 // 0x00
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

// 0x0000000140267A20
void sub_0000000140267A20(Array_140267A20* pThis, Array_140267A20* pOther)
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
    struct WpFirst { Element_140267A20* v; } pFirst_; pFirst_.v = pOther->pData; Element_140267A20*& pFirst = pFirst_.v;
    struct { Element_140267A20* v; } pLastHeld; // non-original: a one-member struct decides the register
    pLastHeld.v = pFirst + pOther->nSize;
    unsigned long long nCount = pLastHeld.v - pFirst;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        Allocator_140267A20* pAllocator = (Allocator_140267A20*)sub_0000000140BB4BD0();
        void* (*pfnAllocate)(Allocator_140267A20*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
        pThis->pData = (Element_140267A20*)pfnAllocate(pAllocator, nCount * sizeof(Element_140267A20), 0x10);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    Element_140267A20* pDest = pThis->pData;
    for (; pFirst != pLastHeld.v; ++pFirst, ++pDest)
        *pDest = *pFirst;
    pThis->nSize = nCount;
}
