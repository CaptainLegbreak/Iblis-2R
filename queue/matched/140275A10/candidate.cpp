// Move assignment of an array: takes the other array's storage when that array owns it, else copies its elements.
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Allocator_140275A10;
struct AllocatorVtbl_140275A10
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Allocator_140275A10* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct Allocator_140275A10
{
    AllocatorVtbl_140275A10* pVtbl;
};
struct Element_140275A10
{
    unsigned long long aWords[39];
};
struct Array_140275A10
{
    Element_140275A10* pData;                 // 0x00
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

// 0x0000000140275A10
void sub_0000000140275A10(Array_140275A10* pThis, Array_140275A10* pOther)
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
    struct WpFirst { Element_140275A10* v; } pFirst_; pFirst_.v = pOther->pData; Element_140275A10*& pFirst = pFirst_.v;
    struct { Element_140275A10* v; } pLastHeld; // non-original: a one-member struct decides the register
    pLastHeld.v = pFirst + pOther->nSize;
    unsigned long long nCount = pLastHeld.v - pFirst;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        Allocator_140275A10* pAllocator = (Allocator_140275A10*)sub_0000000140B3AC60();
        void* (*pfnAllocate)(Allocator_140275A10*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
        pThis->pData = (Element_140275A10*)pfnAllocate(pAllocator, nCount * sizeof(Element_140275A10), 0x10);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    Element_140275A10* pDest = pThis->pData;
    for (; pFirst != pLastHeld.v; ++pDest, ++pFirst)
        *pDest = *pFirst;
    pThis->nSize = nCount;
}
