// 0x00000001409A6D00: opens a one-element gap at pos in an array of 20-byte elements (growing it by half through
// 0x14088CAD0 when full) and returns where the gap is and the ranges still to be constructed or assigned.
struct Allocator_000000014088CAD0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, int nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Value_1409A6D00
{
    float afValue[4];
};
struct Element_1409A6D00
{
    int nKey;
    Value_1409A6D00 tValue;
    Element_1409A6D00& operator=(const Element_1409A6D00& tOther)
    {
        nKey = tOther.nKey;
        tValue = tOther.tValue;
        return *this;
    }
};

struct Array_000000014088CAD0
{
    Element_1409A6D00* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bFlag : 1;
};
void* sub_000000014088CAD0(Array_000000014088CAD0* pThis, unsigned long long nRequired);   // 0x000000014088CAD0

struct Gap_1409A6D00
{
    Element_1409A6D00* pGap;
    Element_1409A6D00* pConstructed;
    Element_1409A6D00* pEnd;
};

static __forceinline Element_1409A6D00* MoveForward(Element_1409A6D00* pFirst, Element_1409A6D00* pLast, Element_1409A6D00* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}

// 0x00000001409A6D00
Gap_1409A6D00* sub_00000001409A6D00(Array_000000014088CAD0* pThis, Gap_1409A6D00* pResult, Element_1409A6D00* pPos)
{
    unsigned long long nIndex = pPos - pThis->pData;
    unsigned long long nOld = pThis->nCount;
    pThis->nCount = nOld + 1;
    if (pThis->nCount <= pThis->nCapacity)
    {
        Element_1409A6D00* pEnd = pThis->pData + nOld;
        if (nIndex + 1 < nOld)
        {
            MoveForward(pThis->pData + nOld - 1, pEnd, pEnd);
            for (Element_1409A6D00* p = pThis->pData + nOld - 1; p != pPos; --p)
                p[0] = p[-1];
            pResult->pGap = pPos;
            pResult->pConstructed = pPos + 1;
            pResult->pEnd = pPos + 1;
        }
        else
        {
            MoveForward(pPos, pEnd, pThis->pData + nIndex + 1);
            pResult->pGap = pPos;
            pResult->pConstructed = pThis->pData + nOld;
            pResult->pEnd = pThis->pData + nIndex + 1;
        }
    }
    else
    {
    Element_1409A6D00* pNew = static_cast<Element_1409A6D00*>(sub_000000014088CAD0(pThis, pThis->nCount));
    Element_1409A6D00* pGap = MoveForward(pThis->pData, pPos, pNew);
    Element_1409A6D00* pAfter = pGap + 1;
    MoveForward(pPos, pThis->pData + nOld, pAfter);
    if (!pThis->bFlag && pThis->pData)
        reinterpret_cast<Allocator_000000014088CAD0*>(&g_0000000141D0CEA0)->Free(pThis->pData);
    pThis->pData = pNew;
    pThis->bFlag = 0;
    pResult->pGap = pGap;
    pResult->pConstructed = pGap;
    pResult->pEnd = pAfter;
    }
    return pResult;
}
