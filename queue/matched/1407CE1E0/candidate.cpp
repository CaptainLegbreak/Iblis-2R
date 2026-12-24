extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_1407CE1E0
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_1407CE1E0(RefCount_1407CE1E0* pRep)
{
    long nCount = *(long*)&pRep->nUses;   // a plain read: an acquiring one would make every path reload the entry
    while (nCount != 0)
    {
        long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);
        if (nOld == nCount)
            return true;
        nCount = nOld;
    }
    return false;
}

struct Weak_1407CE1E0
{
    void* pObject;
    RefCount_1407CE1E0* pRep;
};

struct Shared_1407CE1E0
{
    void* pObject;
    RefCount_1407CE1E0* pRep;
    Shared_1407CE1E0(const Shared_1407CE1E0& o) : pObject(o.pObject), pRep(o.pRep) {}
    Shared_1407CE1E0(const Weak_1407CE1E0& tWeak)
    {
        pObject = tWeak.pObject;
        RefCount_1407CE1E0* p = tWeak.pRep;
        pRep = p;
        if (p && !IncrementIfNonZero_1407CE1E0(p))
            pObject = 0;
    }
};

struct Entry_1407CE1E0
{
    unsigned int nId;                       // 0x00
    int unk0x04;
    char tData[8];                          // 0x08
};

struct EntryRef_1407CE1E0
{
    Entry_1407CE1E0* pEntry;
    EntryRef_1407CE1E0(const EntryRef_1407CE1E0& o) : pEntry(o.pEntry) {}
};

struct Owner_1407CE1E0
{
    unsigned int nId;
};

// non-original: the linker knew that these two keep no reference to the slot
__declspec(noalias) EntryRef_1407CE1E0 sub_00000001407CF2F0(unsigned int nId);   // 0x00000001407CF2F0
__declspec(noalias) void sub_00000001407CEBA0(unsigned int nId, Shared_1407CE1E0 tShared, void* pData);   // 0x00000001407CEBA0
void sub_00000001407CFAC0(int nId);   // 0x00000001407CFAC0

// 0x00000001407CE1E0
void sub_00000001407CE1E0(Owner_1407CE1E0* pThis, const Weak_1407CE1E0* pWeak)
{
    EntryRef_1407CE1E0 tRef = sub_00000001407CF2F0(pThis->nId);
    void* pData = tRef.pEntry->tData;
    if (tRef.pEntry)
    {
        sub_00000001407CEBA0(pThis->nId, *pWeak, pData);
        sub_00000001407CFAC0(tRef.pEntry->nId);
    }
}
