// Finds the first entry of a packed list whose key equals the given one, through a small callable holding the key.
struct Entry_14097F4A0
{
    int nKey;                                   // 0x00
    char aUnknown04[0x14];
    unsigned int nNext;                         // 0x18, offset of the next entry from this one
};

struct List_14097F4A0
{
    char aUnknown00[0x14];
    unsigned int nFirst;                        // 0x14, offset of the first entry from the list
    unsigned int nEnd;                          // 0x18, offset of the end from the list
};

struct Callable_14097F4A0;

struct CallableVtbl_14097F4A0
{
    void (*pfnDestroy)(Callable_14097F4A0* pThis, int nFlags);
    bool (*pfnInvoke)(Callable_14097F4A0* pThis, Entry_14097F4A0** ppEntry);
};

struct Callable_14097F4A0
{
    CallableVtbl_14097F4A0* pVtbl;              // 0x00
};

extern CallableVtbl_14097F4A0 g_000000014175F550;   // 0x000000014175F550

union Holder_14097F4A0
{
    unsigned char bOnHeap : 1;
    unsigned long long nTagged;                 // 0x00: the callable's vtable when inline, else its address | 1
    struct
    {
        CallableVtbl_14097F4A0* pVtbl;          // 0x00
        int nKey;                               // 0x08
        void* pUnknown10;                       // 0x10
        void* pUnknown18;                       // 0x18
        void* pUnknown20;                       // 0x20
    } tInline;

    Callable_14097F4A0* Get()
    {
        Callable_14097F4A0* pCallable = (Callable_14097F4A0*)this;
        if (bOnHeap)
            pCallable = (Callable_14097F4A0*)(nTagged & ~1ull);
        return pCallable;
    }
};

void sub_000000014005F1C0(Holder_14097F4A0* pHolder);   // 0x000000014005F1C0
// iblis: differs Takes the callable holder this unit defines; the verified unit names the same tagged word its own way.

static __forceinline Entry_14097F4A0* Begin_14097F4A0(List_14097F4A0* pList)
{
    if (pList->nEnd == pList->nFirst)
        return nullptr;
    return (Entry_14097F4A0*)((char*)pList + pList->nFirst);
}

static __forceinline Entry_14097F4A0* Next_14097F4A0(List_14097F4A0* pList, Entry_14097F4A0* pEntry)
{
    Entry_14097F4A0* pNext = (Entry_14097F4A0*)((char*)pEntry + pEntry->nNext);
    if (pNext == (Entry_14097F4A0*)((char*)pList + pList->nEnd))
        return nullptr;
    return pNext;
}

// 0x000000014097F4A0
Entry_14097F4A0** sub_000000014097F4A0(List_14097F4A0** ppList, Entry_14097F4A0** ppResult, int nKey)
{
    Holder_14097F4A0 tFind;
    tFind.tInline.nKey = nKey;
    tFind.tInline.pVtbl = &g_000000014175F550;
    for (Entry_14097F4A0* pEntry = Begin_14097F4A0(*ppList); pEntry; pEntry = Next_14097F4A0(*ppList, pEntry))
    {
        Callable_14097F4A0* pCallable = tFind.Get();
        if (pCallable->pVtbl->pfnInvoke(pCallable, &pEntry))
        {
            *ppResult = pEntry;
            goto Done;
        }
    }
    *ppResult = nullptr;
Done:
    Callable_14097F4A0* pCallable;
    if (tFind.bOnHeap)
    {
        pCallable = (Callable_14097F4A0*)(tFind.nTagged & ~1ull);
        if (!pCallable)
            return ppResult;
    }
    else
    {
        pCallable = (Callable_14097F4A0*)&tFind;
    }
    pCallable->pVtbl->pfnDestroy(pCallable, 0);
    sub_000000014005F1C0(&tFind);
    return ppResult;
}
