struct Allocator_140510950;
struct AllocatorVtbl_140510950
{
    void* pSlot0;
    void* (*Alloc)(Allocator_140510950* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct Allocator_140510950
{
    AllocatorVtbl_140510950* pVtbl;
};
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_140510950
{
    int a;
    int b;
    int c;
    int d;
    unsigned long long e;
};

struct Array_140510950
{
    Element_140510950* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x0000000140510950
void sub_0000000140510950(Array_140510950* pArray, Array_140510950* pOther)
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
    struct { const Element_140510950* v; } pFirstHeld;   // non-original: a one-member struct decides the register
    pFirstHeld.v = pOther->pData;
    struct { const Element_140510950* v; } pLastHeld;   // non-original: a one-member struct decides the register
    pLastHeld.v = pFirstHeld.v + pOther->nCount;
    unsigned long long nCount = pLastHeld.v - pFirstHeld.v;
    if (nCount > pArray->nCapacity || !pArray->bNotOwned)
    {
        Allocator_140510950* pAllocator = ((Allocator_140510950*)sub_0000000140B3AC60());
        void* (*pfnAlloc)(Allocator_140510950*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Alloc;
        pArray->pData = (Element_140510950*)pfnAlloc(pAllocator, nCount * sizeof(Element_140510950), 0x10);
        pArray->bNotOwned = 0;
        pArray->nCapacity = nCount;
    }
    Element_140510950* pDest = pArray->pData;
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
