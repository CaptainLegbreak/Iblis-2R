struct Range_14097F5C0
{
    float fMin;     // 0x00
    float fMax;     // 0x04
};

struct Series_14097F5C0
{
    void* pFirst;       // 0x00
    void* pLast;        // 0x08
    void* pEnd;         // 0x10
    Range_14097F5C0 tRange; // 0x18
    int nCount;         // 0x20
};

// 0x000000014097F5C0
Series_14097F5C0* sub_000000014097F5C0(Series_14097F5C0* pThis, Series_14097F5C0* pOther)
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
