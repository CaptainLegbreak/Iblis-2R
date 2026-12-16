// 0x0000000140839110  copies a range of weak references into new storage, locking each one (null object if it is gone)

extern "C" long _InterlockedCompareExchange(long volatile* pDestination, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct sub_0000000140839110_RefCount
{
    void* pVtable;           // 0x00
    long volatile nUses;     // 0x08
    long volatile nWeaks;    // 0x0C

    bool IncrefNz()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
            {
                return true;
            }
            nCount = nOld;
        }
        return false;
    }
};

struct sub_0000000140839110_Entry
{
    void* pObject;                            // 0x00
    sub_0000000140839110_RefCount* pRep;      // 0x08

    sub_0000000140839110_Entry(const sub_0000000140839110_Entry& other)
    {
        pObject = other.pObject;
        pRep = other.pRep;
        if (pRep && !pRep->IncrefNz())
        {
            pObject = 0;
        }
    }
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

void sub_0000000140548190(sub_0000000140839110_Entry* pFirst, sub_0000000140839110_Entry* pLast); // 0x0000000140548190

struct sub_0000000140839110_Backout
{
    sub_0000000140839110_Entry* pFirst;
    sub_0000000140839110_Entry* pLast;

    ~sub_0000000140839110_Backout()
    {
        sub_0000000140548190(pFirst, pLast);
    }
};

// 0x0000000140839110
void sub_0000000140839110(void* pAllocator, sub_0000000140839110_Entry* pFirst, sub_0000000140839110_Entry* pLast, sub_0000000140839110_Entry* pDest)
{
    long long nDelta = (char*)pDest - (char*)pFirst;
    for (; pFirst != pLast; ++pFirst)
    {
        sub_0000000140839110_Entry* p = (sub_0000000140839110_Entry*)((char*)pFirst + nDelta);
        p->pObject = pFirst->pObject;
        p->pRep = pFirst->pRep;
        if (p->pRep && !p->pRep->IncrefNz())
        {
            p->pObject = 0;
        }
    }
    pDest = (sub_0000000140839110_Entry*)((char*)pFirst + nDelta);
    sub_0000000140548190(pDest, pDest);
}
