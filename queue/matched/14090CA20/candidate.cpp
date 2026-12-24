struct Range_14090CA20
{
    float fMin;     // 0x00
    float fMax;     // 0x04
};

struct Series_14090CA20
{
    void* pFirst;       // 0x00
    void* pLast;        // 0x08
    void* pEnd;         // 0x10
    Range_14090CA20 tRange; // 0x18
    int nCount;         // 0x20
};

// 0x000000014090CA20
Series_14090CA20* sub_000000014090CA20(Series_14090CA20* pThis, Series_14090CA20* pOther)
{
    pThis->pFirst = nullptr;
    pThis->pLast = nullptr;
    pThis->pEnd = nullptr;
    pThis->pFirst = pOther->pFirst;
    pThis->pLast = pOther->pLast;
    pThis->pEnd = pOther->pEnd;
    pThis->tRange = pOther->tRange;
    pThis->nCount = pOther->nCount;
    pOther->pFirst = nullptr;
    pOther->pLast = nullptr;
    pOther->pEnd = nullptr;
    return pThis;
}
