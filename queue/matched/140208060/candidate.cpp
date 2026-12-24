// Move assignment of an array: takes the other array's storage when that array owns it, else copies its elements.
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Allocator_140208060;
struct AllocatorVtbl_140208060
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Allocator_140208060* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct Allocator_140208060
{
    AllocatorVtbl_140208060* pVtbl;
};
struct Element_140208060
{
    unsigned int aWords[35];
};
struct Array_140208060
{
    Element_140208060* pData;                 // 0x00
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

// 0x0000000140208060
void sub_0000000140208060(Array_140208060* pThis, Array_140208060* pOther)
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
    struct WpFirst { Element_140208060* v; } pFirst_; pFirst_.v = pOther->pData; Element_140208060*& pFirst = pFirst_.v;
    struct { Element_140208060* v; } pLastHeld; // non-original: a one-member struct decides the register
    pLastHeld.v = pFirst + pOther->nSize;
    unsigned long long nCount = pLastHeld.v - pFirst;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        Allocator_140208060* pAllocator = (Allocator_140208060*)sub_0000000140B3AC60();
        void* (*pfnAllocate)(Allocator_140208060*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
        pThis->pData = (Element_140208060*)pfnAllocate(pAllocator, nCount * sizeof(Element_140208060), 0x10);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    Element_140208060* pDest = pThis->pData;
    for (; pFirst != pLastHeld.v; ++pFirst, ++pDest)
        *pDest = *pFirst;
    pThis->nSize = nCount;
}
