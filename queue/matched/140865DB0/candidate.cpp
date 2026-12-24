struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Pair_140865DB0
{
    void* pFirst;
    void* pSecond;

    Pair_140865DB0& operator=(const Pair_140865DB0& tOther)
    {
        pFirst = tOther.pFirst;
        pSecond = tOther.pSecond;
        return *this;
    }
};

struct Array_140077310
{
    Pair_140865DB0* pData;                      // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bBorrowed : 1;           // set while pData is storage the array does not own
};

void* sub_0000000140077310(Array_140077310* pThis, unsigned long long nRequired);   // 0x0000000140077310

// Makes room for at least nRequired 16-byte elements: moves them to a bigger owned block and frees the old one
// when the array owned it.
// 0x0000000140865DB0
void sub_0000000140865DB0(Array_140077310* pThis, unsigned long long nRequired)
{
    if (nRequired > pThis->nCapacity)
    {
        Pair_140865DB0* pNew = (Pair_140865DB0*)sub_0000000140077310(pThis, nRequired);
        Pair_140865DB0* pDest = pNew;
        Pair_140865DB0* pEnd = pThis->pData + pThis->nCount;
        for (Pair_140865DB0* pSrc = pThis->pData; pSrc != pEnd; ++pSrc, ++pDest)
            *pDest = *pSrc;
        if (!pThis->bBorrowed)
        {
            Pair_140865DB0* pOld = pThis->pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pThis->bBorrowed = 0;
        pThis->pData = pNew;
    }
}
