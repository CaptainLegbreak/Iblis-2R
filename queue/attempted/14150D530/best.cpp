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
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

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

// 0x000000014150D530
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
    struct { const Element_14057F360* v; } pFirstHeld;   // non-original: a one-member struct decides the register
    pFirstHeld.v = pOther->pData;
    struct { const Element_14057F360* v; } pLastHeld;   // non-original: a one-member struct decides the register
    pLastHeld.v = pFirstHeld.v + pOther->nCount;
    unsigned long long nCount = pLastHeld.v - pFirstHeld.v;
    if (nCount > pArray->nCapacity || !pArray->bNotOwned)
    {
        Allocator_14057F360* pAllocator = ((Allocator_14057F360*)sub_0000000140BB4BD0());
        void* (*pfnAlloc)(Allocator_14057F360*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Alloc;
        pArray->pData = (Element_14057F360*)pfnAlloc(pAllocator, nCount * sizeof(Element_14057F360), 0x10);
        pArray->bNotOwned = 0;
        pArray->nCapacity = nCount;
    }
    Element_14057F360* pDest = pArray->pData;
    for (; pFirstHeld.v != pLastHeld.v; ++pFirstHeld.v, ++pDest)
    {
        pDest->a = pFirstHeld.v->a;
        pDest->b = pFirstHeld.v->b;
        pDest->c = pFirstHeld.v->c;
        pDest->d = pFirstHeld.v->d;
        pDest->e = pFirstHeld.v->e;
    }
    pArray->nCount = nCount;
}
