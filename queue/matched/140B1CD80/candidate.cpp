struct Curl_easy_140B1CD80;

typedef void (*LockFn_140B1CD80)(Curl_easy_140B1CD80* pData, int nType, int nAccess, void* pClient);
typedef void (*UnlockFn_140B1CD80)(Curl_easy_140B1CD80* pData, int nType, void* pClient);

struct Curl_share_140B1CD80
{
    unsigned int nDirty;                    // 0x00
    unsigned int nSpecifier;                // 0x04
    char pad08[8];
    LockFn_140B1CD80 pfnLock;               // 0x10
    UnlockFn_140B1CD80 pfnUnlock;           // 0x18
    void* pClientData;                      // 0x20
};

struct Curl_easy_140B1CD80
{
    char pad00[0xE8];
    Curl_share_140B1CD80* pShare;           // 0xE8
};

struct Curl_dns_entry_140B1CD80
{
    void* pAddr;                            // 0x00
    long long nTimestamp;                   // 0x08
    long nInUse;                            // 0x10
};

static inline void Curl_share_lock(Curl_easy_140B1CD80* pData, int nType, int nAccess)
{
    Curl_share_140B1CD80* pShare = pData->pShare;
    if (!pShare)
        return;
    if (pShare->nSpecifier & (1 << nType))
    {
        if (pShare->pfnLock)
            pShare->pfnLock(pData, nType, nAccess, pShare->pClientData);
    }
}

static inline void Curl_share_unlock(Curl_easy_140B1CD80* pData, int nType)
{
    Curl_share_140B1CD80* pShare = pData->pShare;
    if (!pShare)
        return;
    if (pShare->nSpecifier & (1 << nType))
    {
        if (pShare->pfnUnlock)
            pShare->pfnUnlock(pData, nType, pShare->pClientData);
    }
}

Curl_dns_entry_140B1CD80* sub_0000000140B1CAE0(Curl_easy_140B1CD80* pData, const char* szHostName, int nPort);   // 0x0000000140B1CAE0

// Looks up a cached DNS entry under the DNS share lock and marks it in use.
// 0x0000000140B1CD80
Curl_dns_entry_140B1CD80* sub_0000000140B1CD80(Curl_easy_140B1CD80* pData, const char* szHostName, int nPort)
{
    Curl_share_lock(pData, 3, 2);
    Curl_dns_entry_140B1CD80* pDns = sub_0000000140B1CAE0(pData, szHostName, nPort);
    if (pDns)
        pDns->nInUse++;
    Curl_share_unlock(pData, 3);
    return pDns;
}
