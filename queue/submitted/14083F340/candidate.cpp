extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_14083F340
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_14083F340(RefCount_14083F340* pRep)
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

struct Weak_14083F340
{
    void* pObject;
    RefCount_14083F340* pRep;
};

struct Shared_14083F340
{
    void* pObject;
    RefCount_14083F340* pRep;
    Shared_14083F340(const Shared_14083F340& o) : pObject(o.pObject), pRep(o.pRep) {}
    Shared_14083F340(const Weak_14083F340& tWeak)
    {
        pObject = tWeak.pObject;
        RefCount_14083F340* p = tWeak.pRep;
        pRep = p;
        if (p && !IncrementIfNonZero_14083F340(p))
            pObject = 0;
    }
};

struct Entry_14083F340
{
    unsigned int nId;                       // 0x00
    int unk0x04;
    char tData[8];                          // 0x08
};

struct EntryRef_14083F340
{
    Entry_14083F340* pEntry;
    EntryRef_14083F340(const EntryRef_14083F340& o) : pEntry(o.pEntry) {}
};

struct Owner_14083F340
{
    unsigned int nId;
};

// non-original: the linker knew that these two keep no reference to the slot
__declspec(noalias) EntryRef_14083F340 sub_0000000140840450(unsigned int nId);   // 0x0000000140840450
__declspec(noalias) void sub_000000014083FD00(unsigned int nId, Shared_14083F340 tShared, void* pData);   // 0x000000014083FD00
void sub_0000000140840C20(int nId);   // 0x0000000140840C20

// 0x000000014083F340
void sub_000000014083F340(Owner_14083F340* pThis, const Weak_14083F340* pWeak)
{
    EntryRef_14083F340 tRef = sub_0000000140840450(pThis->nId);
    void* pData = tRef.pEntry->tData;
    if (tRef.pEntry)
    {
        sub_000000014083FD00(pThis->nId, *pWeak, pData);
        sub_0000000140840C20(tRef.pEntry->nId);
    }
}
