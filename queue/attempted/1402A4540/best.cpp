struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Elem_1402A4540
{
    unsigned char aData[0x781];
};

struct Vector_1402A4540
{
    Elem_1402A4540* pData;                      // 0x00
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

    void Construct(Vector_1402A4540* pOther);
};

// Move-constructs from pOther when it owns its buffer; otherwise copies its elements into this vector's buffer.
// 0x00000001402A4540
void Vector_1402A4540::Construct(Vector_1402A4540* pOther)
{
    Vector_1402A4540* pThis = this;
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
    Elem_1402A4540* pBegin = pOther->pData;
    Elem_1402A4540* pEnd = pBegin + pOther->nSize;
    long long nCount = pEnd - pBegin;
    if ((unsigned long long)nCount > pThis->nCapacity || !pThis->bExternal)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
        pThis->pData = (Elem_1402A4540*)pfnAlloc(pAllocator, nCount * sizeof(Elem_1402A4540), 16);
        pThis->nCapacityBits = nCount & 0x7FFFFFFFFFFFFFFFull;
    }
    Elem_1402A4540* pDest = pThis->pData;
    for (; pBegin != pEnd; ++pBegin, ++pDest)
        *pDest = *pBegin;
    pThis->nSize = nCount;
}
