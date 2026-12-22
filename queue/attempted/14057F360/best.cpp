struct Allocator_14057F360;
struct AllocatorVtbl_14057F360
{
    void* pSlot0;
    void* (*Alloc)(Allocator_14057F360* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct Allocator_14057F360
{
    AllocatorVtbl_14057F360* pVtbl;
};
Allocator_14057F360* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_14057F360
{
    int a;
    int b;
    int c;
    int d;
    unsigned long long e;
};

struct Array_14057F360
{
    Element_14057F360* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x000000014057F360
void sub_000000014057F360(Array_14057F360* pArray, Array_14057F360* pOther)
{
    if (!pOther->bNotOwned)
    {
        pArray->pData = pOther->pData;
        pArray->bNotOwned = 0;
        pArray->nCount = pOther->nCount;
        pArray->nCapacity = pOther->nCapacity;
        pOther->pData = nullptr;
        pOther->nCount = 0;
        pOther->nCapacity = 0;
        return;
    }
    pArray->nCount = 0;
    const Element_14057F360* pFirst = pOther->pData;
    const Element_14057F360* pLast = pFirst + pOther->nCount;
    unsigned long long nCount = pLast - pFirst;
    if (nCount > pArray->nCapacity || !pArray->bNotOwned)
    {
        Allocator_14057F360* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAlloc)(Allocator_14057F360*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Alloc;
        pArray->pData = (Element_14057F360*)pfnAlloc(pAllocator, nCount * sizeof(Element_14057F360), 0x10);
        pArray->bNotOwned = 0;
        pArray->nCapacity = nCount;
    }
    Element_14057F360* pDest = pArray->pData;
    for (; pFirst != pLast; ++pFirst, ++pDest)
    {
        pDest->a = pFirst->a;
        pDest->b = pFirst->b;
        pDest->c = pFirst->c;
        pDest->d = pFirst->d;
        pDest->e = pFirst->e;
    }
    pArray->nCount = nCount;
}
