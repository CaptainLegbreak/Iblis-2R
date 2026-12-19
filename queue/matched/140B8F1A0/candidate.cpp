// libcurl Curl_conncache_find_bundle: builds the "<port><host>" key for a connection and
// looks its bundle up in the connection cache hash.

#include <string.h>

int sub_0000000140B966C0(char* pBuffer, unsigned long long nCapacity, const char* szFormat, ...);   // 0x0000000140B966C0

struct Easy_140B8F1A0;

typedef void (*LockFunc_140B8F1A0)(Easy_140B8F1A0* pData, int nType, int nAccess, void* pUser);

struct Share_140B8F1A0
{
    int nDirty;
    unsigned int nSpecifier;        // 0x04
    void* p08;
    LockFunc_140B8F1A0 pfnLock;     // 0x10
    void* p18;
    void* pClientData;              // 0x20
};

struct Easy_140B8F1A0
{
    char aPad[0xE8];
    Share_140B8F1A0* pShare;        // 0xE8
};

struct Connection_140B8F1A0
{
    char aPad00[0xA8];
    const char* szHostName;         // 0xA8
    char aPadB0[0xD8 - 0xB0];
    const char* szConnToHostName;   // 0xD8
    char aPadE0[0x130 - 0xE0];
    const char* szHttpProxyName;    // 0x130
    char aPad138[0x158 - 0x138];
    int nPort;                      // 0x158
    int nRemotePort;                // 0x15C
    char aPad160[0x3A4 - 0x160];
    bool bHttpProxy;                // 0x3A4
    bool b3A5;
    bool b3A6;
    bool bTunnelProxy;              // 0x3A7
    bool b3A8;
    bool b3A9;
    bool b3AA;
    bool b3AB;
    bool bConnToHost;               // 0x3AC
};

struct ListElement_140B8F1A0
{
    void* pPtr;
    ListElement_140B8F1A0* pPrev;
    ListElement_140B8F1A0* pNext;   // 0x10
};

struct List_140B8F1A0
{
    ListElement_140B8F1A0* pHead;
    ListElement_140B8F1A0* pTail;
    void* pfnDestroy;
    unsigned long long nSize;
};

struct HashElement_140B8F1A0
{
    ListElement_140B8F1A0 tList;
    void* pValue;                   // 0x18
    unsigned long long nKeyLength;  // 0x20
    char aKey[1];                   // 0x28
};

struct Hash_140B8F1A0
{
    List_140B8F1A0* pTable;
    unsigned long long (*pfnHash)(void* pKey, unsigned long long nKeyLength, unsigned long long nSlots);
    unsigned long long (*pfnCompare)(void* pKey1, unsigned long long nKeyLength1, void* pKey2, unsigned long long nKeyLength2);
    void* pfnDestroy;
    int nSlots;                     // 0x20
    unsigned long long nSize;
};

struct ConnCache_140B8F1A0
{
    Hash_140B8F1A0 tHash;
};

static __forceinline void hashkey(Connection_140B8F1A0* pConn, char* pBuffer, unsigned long long nLength, const char** pHost)
{
    const char* szHost;
    long nPort = pConn->nRemotePort;
    if (pConn->bHttpProxy && !pConn->bTunnelProxy)
    {
        szHost = pConn->szHttpProxyName;
        nPort = pConn->nPort;
    }
    else if (pConn->bConnToHost)
        szHost = pConn->szConnToHostName;
    else
        szHost = pConn->szHostName;
    if (pHost)
        *pHost = szHost;
    sub_0000000140B966C0(pBuffer, nLength, "%ld%s", nPort, szHost);
}

static __forceinline void* Curl_hash_pick(Hash_140B8F1A0* pHash, void* pKey, unsigned long long nKeyLength)
{
    if (pHash)
    {
        List_140B8F1A0* pList = &pHash->pTable[pHash->pfnHash(pKey, nKeyLength, pHash->nSlots)];
        for (ListElement_140B8F1A0* pElement = pList->pHead; pElement; pElement = pElement->pNext)
        {
            HashElement_140B8F1A0* pEntry = (HashElement_140B8F1A0*)pElement->pPtr;
            if (pHash->pfnCompare(pEntry->aKey, pEntry->nKeyLength, pKey, nKeyLength))
                return pEntry->pValue;
        }
    }
    return 0;
}

// 0x0000000140B8F1A0
void* sub_0000000140B8F1A0(Easy_140B8F1A0* pData, Connection_140B8F1A0* pConn, ConnCache_140B8F1A0* pCache, const char** pHost)
{
    void* pBundle = 0;
    Share_140B8F1A0* pShare = pData->pShare;
    if (pShare && (pShare->nSpecifier & (1 << 5)) && pShare->pfnLock)
        pShare->pfnLock(pData, 5, 2, pShare->pClientData);
    if (pCache)
    {
        char aKey[128];
        hashkey(pConn, aKey, sizeof(aKey), pHost);
        pBundle = Curl_hash_pick(&pCache->tHash, aKey, strlen(aKey));
    }
    return pBundle;
}
