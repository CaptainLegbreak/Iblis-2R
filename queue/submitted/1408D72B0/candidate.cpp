struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Pair_1408D72B0
{
    void* pFirst;
    void* pSecond;

    Pair_1408D72B0& operator=(const Pair_1408D72B0& tOther)
    {
        pFirst = tOther.pFirst;
        pSecond = tOther.pSecond;
        return *this;
    }
};

struct Array_140086020
{
    Pair_1408D72B0* pData;                      // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bBorrowed : 1;           // set while pData is storage the array does not own
};

void* sub_0000000140086020(Array_140086020* pThis, unsigned long long nRequired);   // 0x0000000140086020

// Makes room for at least nRequired 16-byte elements: moves them to a bigger owned block and frees the old one
// when the array owned it.
// 0x00000001408D72B0
void sub_00000001408D72B0(Array_140086020* pThis, unsigned long long nRequired)
{
    if (nRequired > pThis->nCapacity)
    {
        Pair_1408D72B0* pNew = (Pair_1408D72B0*)sub_0000000140086020(pThis, nRequired);
        Pair_1408D72B0* pDest = pNew;
        Pair_1408D72B0* pEnd = pThis->pData + pThis->nCount;
        for (Pair_1408D72B0* pSrc = pThis->pData; pSrc != pEnd; ++pSrc, ++pDest)
            *pDest = *pSrc;
        if (!pThis->bBorrowed)
        {
            Pair_1408D72B0* pOld = pThis->pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pThis->bBorrowed = 0;
        pThis->pData = pNew;
    }
}
