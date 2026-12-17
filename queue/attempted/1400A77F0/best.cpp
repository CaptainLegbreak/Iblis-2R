inline void* operator new(unsigned long long nSize, void* pWhere) noexcept { return pWhere; }
// Appends an 8-byte item, growing the array by half (at least one slot) when it is full.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);   // 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);                                          // 0x20
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_1400A77F0
{
    unsigned long long* pData;                  // 0x00
    unsigned long long nCount;                  // 0x08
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
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
            unsigned long long* pNew = static_cast<unsigned long long*>(pfnAlloc(pAllocator, nNew * sizeof(unsigned long long), 16));
            unsigned long long* pSrc = pData;
            unsigned long long* pEnd = pData + nCount;
            unsigned long long* pDest = pNew;
            while (pSrc != pEnd)
                *pDest++ = *pSrc++;
            unsigned long long* pOld = pData;
            if (!bNotOwned)
                sub_0000000140BB4BD0()->Free(pOld);
            bNotOwned = 0;
            pData = pNew;
        }
    }
};

// 0x00000001400A77F0
void sub_00000001400A77F0(Array_1400A77F0* pArray, const unsigned long long* pValue)
{
    if (pArray->nCount == pArray->nCapacity)
        pArray->Reserve(pArray->nCapacity + 1);
    unsigned long long* pSlot = pArray->pData + pArray->nCount;
    __assume(pSlot != nullptr);
    new (pSlot) unsigned long long(*pValue);
    ++pArray->nCount;
}
