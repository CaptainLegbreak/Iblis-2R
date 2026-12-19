// libcurl (lib/hostip.c): Curl_resolv_unlock with freednsentry, Curl_freeaddrinfo and the share lock inlined.
// Curl_cfree
typedef void (*FreeFn_140B974B0)(void* pMemory);
extern FreeFn_140B974B0 gpfn_0000000141997548;   // 0x0000000141997548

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

struct Curl_addrinfo_140B974B0
{
    char pad00[0x28];
    Curl_addrinfo_140B974B0* pNext;         // 0x28
};

struct Curl_dns_entry_140B974B0
{
    Curl_addrinfo_140B974B0* pAddr;         // 0x00
    long long nTimestamp;                   // 0x08
    long nInUse;                            // 0x10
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

static inline void Curl_freeaddrinfo(Curl_addrinfo_140B974B0* pHead)
{
    Curl_addrinfo_140B974B0* pNext;
    for (Curl_addrinfo_140B974B0* pAddr = pHead; pAddr; pAddr = pNext)
    {
        pNext = pAddr->pNext;
        gpfn_0000000141997548(pAddr);
    }
}

static inline void freednsentry(void* pFreeThis)
{
    Curl_dns_entry_140B974B0* pDns = (Curl_dns_entry_140B974B0*)pFreeThis;
    pDns->nInUse--;
    if (pDns->nInUse == 0)
    {
        Curl_freeaddrinfo(pDns->pAddr);
        gpfn_0000000141997548(pDns);
    }
}

// 0x140B974B0
void sub_0000000140B974B0(Curl_easy_140B974B0* pData, Curl_dns_entry_140B974B0* pDns)
{
    if (pData && pData->pShare)
        Curl_share_lock(pData, 3, 2);
    freednsentry(pDns);
    if (pData && pData->pShare)
        Curl_share_unlock(pData, 3);
}
