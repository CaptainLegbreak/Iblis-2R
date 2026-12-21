// libcurl (lib/hostip.c): Curl_hostcache_clean, with the share lock, Curl_hash_clean (comp == NULL) and
// Curl_llist_remove inlined.
struct Curl_easy_140B974B0;

typedef void (*LockFn_140B974B0)(Curl_easy_140B974B0* pData, int nType, int nAccess, void* pClient);
typedef void (*UnlockFn_140B974B0)(Curl_easy_140B974B0* pData, int nType, void* pClient);

struct Curl_share_140B974B0
{
    unsigned int nDirty;                    // 0x00
    unsigned int nSpecifier;                // 0x04
    char pad08[8];
    LockFn_140B974B0 pfnLock;               // 0x10
    UnlockFn_140B974B0 pfnUnlock;           // 0x18
    void* pClientData;                      // 0x20
};

struct Curl_easy_140B974B0
{
    char pad00[0xE8];
    Curl_share_140B974B0* pShare;           // 0xE8
};

static inline void Curl_share_lock(Curl_easy_140B974B0* pData, int nType, int nAccess)
{
    Curl_share_140B974B0* pShare = pData->pShare;
    if (!pShare)
        return;
    if (pShare->nSpecifier & (1 << nType))
    {
        if (pShare->pfnLock)
            pShare->pfnLock(pData, nType, nAccess, pShare->pClientData);
    }
}

static inline void Curl_share_unlock(Curl_easy_140B974B0* pData, int nType)
{
    Curl_share_140B974B0* pShare = pData->pShare;
    if (!pShare)
        return;
    if (pShare->nSpecifier & (1 << nType))
    {
        if (pShare->pfnUnlock)
            pShare->pfnUnlock(pData, nType, pShare->pClientData);
    }
}

struct Link_140B937E0
{
    void* pOwner;                               // 0x00
    Link_140B937E0* pPrev;                      // 0x08
    Link_140B937E0* pNext;                      // 0x10
};

struct List_140B937E0
{
    Link_140B937E0* pHead;                      // 0x00
    Link_140B937E0* pTail;                      // 0x08
    void (*pfnRemoved)(void* pContext, void* pOwner);   // 0x10
    unsigned long long nCount;                  // 0x18
};

static inline void Curl_llist_remove(List_140B937E0* pList, Link_140B937E0* pLink, void* pContext)
{
    if (!pLink || !pList->nCount)
        return;
    if (pLink == pList->pHead)
    {
        pList->pHead = pLink->pNext;
        if (!pList->pHead)
            pList->pTail = 0;
        else
            pLink->pNext->pPrev = 0;
    }
    else
    {
        if (!pLink->pPrev)
            pList->pHead = pLink->pNext;
        else
            pLink->pPrev->pNext = pLink->pNext;
        if (!pLink->pNext)
            pList->pTail = pLink->pPrev;
        else
            pLink->pNext->pPrev = pLink->pPrev;
    }
    void* pOwner = pLink->pOwner;
    pLink->pOwner = 0;
    pLink->pPrev = 0;
    pLink->pNext = 0;
    --pList->nCount;
    if (pList->pfnRemoved)
        pList->pfnRemoved(pContext, pOwner);
}

struct Curl_hash_140B976E0
{
    List_140B937E0* table;                  // 0x00
    void* hash_func;                        // 0x08
    void* comp_func;                        // 0x10
    void* dtor;                             // 0x18
    int slots;                              // 0x20
    unsigned long long size;                // 0x28
};

static inline void Curl_hash_clean(Curl_hash_140B976E0* h)
{
    if (!h)
        return;
    for (int i = 0; i < h->slots; ++i)
    {
        List_140B937E0* list = &h->table[i];
        Link_140B937E0* le = list->pHead;
        while (le)
        {
            Link_140B937E0* lnext = le->pNext;
            Curl_llist_remove(list, le, h);
            --h->size;
            le = lnext;
        }
    }
}

// 0x0000000140B976E0
void sub_0000000140B976E0(Curl_easy_140B974B0* data, Curl_hash_140B976E0* hash)
{
    if (data && data->pShare)
        Curl_share_lock(data, 3, 2);
    Curl_hash_clean(hash);
    if (data && data->pShare)
        Curl_share_unlock(data, 3);
}
