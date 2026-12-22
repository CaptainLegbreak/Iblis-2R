extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);

struct Entry_14092DD10
{
    unsigned int nKey;    // 0x00
    void* pValue;         // 0x08

    Entry_14092DD10& operator=(const Entry_14092DD10& tOther)
    {
        nKey = tOther.nKey;
        pValue = tOther.pValue;
        return *this;
    }
};

struct Table_14092DD10
{
    unsigned char pad00[0x98];
    Entry_14092DD10* pEntries;       // 0x98
    unsigned long long nCount;       // 0xA0
    unsigned char padA8[0x10];
    _RTL_SRWLOCK tLock;              // 0xB8
};

inline Entry_14092DD10* LowerBound_14092DD10(Entry_14092DD10* pFirst, Entry_14092DD10* pLast, unsigned int nKey)
{
    while (pFirst != pLast)
    {
        Entry_14092DD10* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}

inline void Erase_14092DD10(Table_14092DD10* pThis, Entry_14092DD10* pWhere)
{
    Entry_14092DD10* pEnd = pThis->pEntries + pThis->nCount;
    for (Entry_14092DD10* p = pWhere + 1; p != pEnd; ++p)
        p[-1] = *p;
    pThis->nCount = pThis->nCount - 1;
}

// Removes the entry with the key from the sorted table, under the table's lock.
// 0x000000014092DD10
void sub_000000014092DD10(Table_14092DD10* pThis, unsigned int nKey)
{
    // Non-original, no code: one more use, which settles the order in which the registers are given out.
    { void* pNone; if (pThis) pNone = 0; else pNone = (void*)(pThis); if (pNone) { _ReadWriteBarrier(); } }

    AcquireSRWLockExclusive(&pThis->tLock);
    Entry_14092DD10* pEnd = pThis->pEntries + pThis->nCount;
    Entry_14092DD10* pFound = LowerBound_14092DD10(pThis->pEntries, pEnd, nKey);
    if (pFound != pEnd && !(nKey < pFound->nKey))
        Erase_14092DD10(pThis, pFound);
    ReleaseSRWLockExclusive(&pThis->tLock);
}
