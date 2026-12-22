// Erases a range of a vector of 0x58-byte records that hang in an intrusive list: moves the tail down, relinking each
// moved record, unlinks the ones left over and returns the position.
struct Link_1405F8C70
{
    Link_1405F8C70* pNext;                  // 0x00
    Link_1405F8C70* pPrev;                  // 0x08

    __forceinline void Unlink()
    {
        if (pNext)
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
        }
    }
    __forceinline void operator=(Link_1405F8C70&& tOther)
    {
        Unlink();
        pPrev = tOther.pPrev;
        pNext = tOther.pNext;
        if (pPrev)
            pPrev->pNext = this;
        if (pNext)
            pNext->pPrev = this;
        tOther.pPrev = nullptr;
        tOther.pNext = nullptr;
    }
    __forceinline ~Link_1405F8C70()
    {
        Unlink();
        pPrev = nullptr;
        pNext = nullptr;
    }
};
struct GroupA_1405F8C70
{
    int n18;                                // 0x18
    unsigned char b1C;                      // 0x1C

    __forceinline void operator=(const GroupA_1405F8C70& t)
    {
        n18 = t.n18;
        b1C = t.b1C;
    }
};
struct GroupB_1405F8C70
{
    int n20;                                // 0x20
    int n24;                                // 0x24

    __forceinline void operator=(const GroupB_1405F8C70& t)
    {
        n20 = t.n20;
        n24 = t.n24;
    }
};
struct Record_1405F8C70
{
    void* p00;                              // 0x00
    int n08;                                // 0x08
    short n0C;                              // 0x0C
    int n10;                                // 0x10
    int n14;                                // 0x14
    GroupA_1405F8C70 t18;                   // 0x18
    GroupB_1405F8C70 t20;                   // 0x20
    void* p28;                              // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    int n40;                                // 0x40
    Link_1405F8C70 tLink;                   // 0x48

    __forceinline void operator=(Record_1405F8C70&& t)
    {
        p00 = t.p00;
        n08 = t.n08;
        n0C = t.n0C;
        n10 = t.n10;
        n14 = t.n14;
        t18 = t.t18;
        t20 = t.t20;
        // non-original: volatile keeps the four assignments the original makes (one per member of a union of pointers)
        *(void* volatile*)&p28 = *(void* volatile*)&t.p28;
        *(void* volatile*)&p28 = *(void* volatile*)&t.p28;
        *(void* volatile*)&p28 = *(void* volatile*)&t.p28;
        *(void* volatile*)&p28 = *(void* volatile*)&t.p28;
        p30 = t.p30;
        p38 = t.p38;
        n40 = t.n40;
        tLink = static_cast<Link_1405F8C70&&>(t.tLink);
    }
};
struct Vector_1405F8C70
{
    Record_1405F8C70* pData;                // 0x00
    unsigned long long nSize;               // 0x08
};

static __forceinline Record_1405F8C70* Move(Record_1405F8C70* pFrom, Record_1405F8C70* pTo, Record_1405F8C70* pDest)
{
    for (; pFrom != pTo; ++pFrom, ++pDest)
        *pDest = static_cast<Record_1405F8C70&&>(*pFrom);
    return pDest;
}
// 0x00000001405F8C70
Record_1405F8C70* sub_00000001405F8C70(Vector_1405F8C70* pVector, Record_1405F8C70* pFirst, Record_1405F8C70* pLast)
{ Record_1405F8C70*& l_pFirst = pFirst;
    if (l_pFirst == pLast)
        return pLast;
    Record_1405F8C70* pEnd = pVector->pData + pVector->nSize;
    Record_1405F8C70* pDest = Move(pLast, pEnd, l_pFirst);
    Record_1405F8C70* pOldEnd = pVector->pData + pVector->nSize;
    for (Record_1405F8C70* p = pDest; p != pOldEnd; ++p)
        p->~Record_1405F8C70();
    pVector->nSize = pDest - pVector->pData;
    return l_pFirst;
}
