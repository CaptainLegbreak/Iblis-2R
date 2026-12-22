// iblis: std:c++17
// Appends a pointer to an array, growing it by half (at least one slot) when full; a value that lives inside the
// array is re-read from its new place after the grow.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);   // 0x10
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);                                          // 0x20
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_1402CA6E0
{
    void** pData;                               // 0x00
    unsigned long long nCount;                  // 0x10
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + (nCapacity >> 1);
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            void** pNew = static_cast<void**>(sub_0000000140BB4BD0()->Alloc(nNew * sizeof(void*), 16));
            void** pSrc = pData;
            void** pEndLocal = pData + nCount;
    void**& pEnd = pEndLocal;
            void** pDest = pNew;
            while (pSrc != pEnd)
                *pDest++ = *pSrc++;
            if (!bNotOwned)
            {
                void* pOld = pData;
                sub_0000000140BB4BD0()->Free(pOld);
            }
            bNotOwned = 0;
            pData = pNew;
        }
    }
};

// 0x00000001402CA6E0
void sub_00000001402CA6E0(Array_1402CA6E0* pArray, void* const& pValue)
{
    unsigned long long nIndex = &pValue - pArray->pData;
    if (pArray->nCount == pArray->nCapacity)
        pArray->Reserve(pArray->nCapacity + 1);
    void** pSlot = &pArray->pData[pArray->nCount];
    if (nIndex < pArray->nCount)
        *pSlot = pArray->pData[nIndex];
    else
        *pSlot = pValue;
    ++pArray->nCount;
}
