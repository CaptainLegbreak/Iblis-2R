struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Elem_140267630
{
    unsigned short aData[17];
};

struct Vector_140267630
{
    Elem_140267630* pData;                      // 0x00
    unsigned long long nSize;                   // 0x08
    union
    {
        struct
        {
            unsigned long long nCapacity : 63;  // 0x10
            unsigned long long bExternal : 1;
        };
        unsigned long long nCapacityBits;
    };
};

// Move-constructs from pOther when it owns its buffer; otherwise copies its elements into this vector's buffer.
// 0x0000000140267630
void sub_0000000140267630(Vector_140267630* pThis, Vector_140267630* pOther)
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
    const Elem_140267630* pBegin = pOther->pData;
    const Elem_140267630* pEnd = pOther->pData + pOther->nSize;
    unsigned long long nCount = pEnd - pBegin;
    if (nCount > pThis->nCapacity || !pThis->bExternal)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
        pThis->pData = (Elem_140267630*)pfnAlloc(pAllocator, nCount * sizeof(Elem_140267630), 16);
        pThis->nCapacityBits = nCount & 0x7FFFFFFFFFFFFFFFull;
    }
    Elem_140267630* pDest = pThis->pData;
    for (; pBegin != pEnd; ++pBegin, ++pDest)
        *pDest = *pBegin;
    pThis->nSize = nCount;
}
