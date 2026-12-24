// Move assignment of an array: takes the other array's storage when that array owns it, else copies its elements.
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Allocator_1402205A0;
struct AllocatorVtbl_1402205A0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Allocator_1402205A0* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct Allocator_1402205A0
{
    AllocatorVtbl_1402205A0* pVtbl;
};
struct Element_1402205A0
{
    unsigned long long aWords[6];
};
struct Array_1402205A0
{
    Element_1402205A0* pData;                 // 0x00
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

// 0x00000001402205A0
void sub_00000001402205A0(Array_1402205A0* pThis, Array_1402205A0* pOther)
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
    struct WpFirst { Element_1402205A0* v; } pFirst_; pFirst_.v = pOther->pData; Element_1402205A0*& pFirst = pFirst_.v;
    struct { Element_1402205A0* v; } pLastHeld; // non-original: a one-member struct decides the register
    pLastHeld.v = pFirst + pOther->nSize;
    unsigned long long nCount = pLastHeld.v - pFirst;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        Allocator_1402205A0* pAllocator = (Allocator_1402205A0*)sub_0000000140B3AC60();
        void* (*pfnAllocate)(Allocator_1402205A0*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
        pThis->pData = (Element_1402205A0*)pfnAllocate(pAllocator, nCount * sizeof(Element_1402205A0), 0x10);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    Element_1402205A0* pDest = pThis->pData;
    for (; pFirst != pLastHeld.v; ++pFirst, ++pDest)
        *pDest = *pFirst;
    pThis->nSize = nCount;
}
