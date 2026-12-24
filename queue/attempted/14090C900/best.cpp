// Finds the first entry of a packed list whose key equals the given one, through a small callable holding the key.
struct Entry_14090C900
{
    int nKey;                                   // 0x00
    char aUnknown04[0x14];
    unsigned int nNext;                         // 0x18, offset of the next entry from this one
};

struct List_14090C900
{
    char aUnknown00[0x14];
    unsigned int nFirst;                        // 0x14, offset of the first entry from the list
    unsigned int nEnd;                          // 0x18, offset of the end from the list
};

struct Callable_14090C900;

struct CallableVtbl_14090C900
{
    void (*pfnDestroy)(Callable_14090C900* pThis, int nFlags);
    bool (*pfnInvoke)(Callable_14090C900* pThis, Entry_14090C900** ppEntry);
};

struct Callable_14090C900
{
    CallableVtbl_14090C900* pVtbl;              // 0x00
};

extern CallableVtbl_14090C900 g_0000000141672368;   // 0x0000000141672368

union Holder_14090C900
{
    unsigned char bOnHeap : 1;
    unsigned long long nTagged;                 // 0x00: the callable's vtable when inline, else its address | 1
    struct
    {
        CallableVtbl_14090C900* pVtbl;          // 0x00
        int nKey;                               // 0x08
        void* pUnknown10;                       // 0x10
        void* pUnknown18;                       // 0x18
        void* pUnknown20;                       // 0x20
    } tInline;

    Callable_14090C900* Get()
    {
        Callable_14090C900* pCallable = (Callable_14090C900*)this;
        if (bOnHeap)
            pCallable = (Callable_14090C900*)(nTagged & ~1ull);
        return pCallable;
    }
};

void sub_000000014005EF70(Holder_14090C900* pHolder);   // 0x000000014005EF70
// iblis: differs Takes the callable holder this unit defines; the verified unit names the same tagged word its own way.

static __forceinline Entry_14090C900* Begin_14090C900(List_14090C900* pList)
{
    if (pList->nEnd == pList->nFirst)
        return nullptr;
    return (Entry_14090C900*)((char*)pList + pList->nFirst);
}

static __forceinline Entry_14090C900* Next_14090C900(List_14090C900* pList, Entry_14090C900* pEntry)
{
    Entry_14090C900* pNext = (Entry_14090C900*)((char*)pEntry + pEntry->nNext);
    if (pNext == (Entry_14090C900*)((char*)pList + pList->nEnd))
        return nullptr;
    return pNext;
}

// 0x000000014090C900
Entry_14090C900** sub_000000014090C900(List_14090C900** ppList, Entry_14090C900** ppResult, int nKey)
{
    Holder_14090C900 tFind;
    tFind.tInline.nKey = nKey;
    tFind.tInline.pVtbl = &g_0000000141672368;
    for (Entry_14090C900* pEntry = Begin_14090C900(*ppList); pEntry; pEntry = Next_14090C900(*ppList, pEntry))
    {
        Callable_14090C900* pCallable = tFind.Get();
        if (pCallable->pVtbl->pfnInvoke(pCallable, &pEntry))
        {
            *ppResult = pEntry;
            goto Done;
        }
    }
    *ppResult = nullptr;
Done:
    Callable_14090C900* pCallable;
    if (tFind.bOnHeap)
    {
        pCallable = (Callable_14090C900*)(tFind.nTagged & ~1ull);
        if (!pCallable)
            return ppResult;
    }
    else
    {
        pCallable = (Callable_14090C900*)&tFind;
    }
    pCallable->pVtbl->pfnDestroy(pCallable, 0);
    sub_000000014005EF70(&tFind);
    return ppResult;
}
