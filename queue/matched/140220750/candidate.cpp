struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60

struct Elem_140220750
{
    unsigned short aData[17];
};

struct Vector_140220750
{
    Elem_140220750* pData;    // 0x00
    unsigned long long nSize; // 0x08
    union
    {
        struct
        {
            unsigned long long nCapacity : 63; // 0x10
            unsigned long long bExternal : 1;
        };
        unsigned long long nCapacityBits;
    };
};

// Move-constructs from pOther when it owns its buffer; otherwise copies its elements into this vector's buffer.
// 0x0000000140220750
void sub_0000000140220750(Vector_140220750* pThis, Vector_140220750* pOther)
{
    if (!pOther->bExternal)
    {
        pThis->pData = pOther->pData;
        pThis->bExternal = 0;
        pThis->nSize = pOther->nSize;
        pThis->nCapacity = pOther->nCapacity;
        pOther->pData = nullptr;
        pOther->nSize = 0;
        pOther->nCapacity = 0;
        return;
    }

    pThis->nSize = 0;
    struct W_pBegin_0
    {
        const Elem_140220750* v;
    };
    W_pBegin_0 w_pBegin;
    w_pBegin.v = pOther->pData;
    struct { const Elem_140220750* v; } pEndHeld;   // non-original: a one-member struct decides the register
    pEndHeld.v = pOther->pData + pOther->nSize;
    unsigned long long nCount = pEndHeld.v - w_pBegin.v;
    if (nCount > pThis->nCapacity || !pThis->bExternal)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
        pThis->pData = (Elem_140220750*)pfnAlloc(pAllocator, nCount * sizeof(Elem_140220750), 16);
        pThis->nCapacityBits = nCount & 0x7FFFFFFFFFFFFFFFull;
    }
    Elem_140220750* pDest = pThis->pData;
    for (; w_pBegin.v != pEndHeld.v; ++w_pBegin.v, ++pDest)
        *pDest = *w_pBegin.v;
    pThis->nSize = nCount;
}
