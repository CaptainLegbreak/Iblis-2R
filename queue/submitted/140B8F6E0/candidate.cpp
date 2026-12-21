// libcurl Curl_conncache_foreach: calls func for every connection in the cache under the share lock, and stops
// early (returning true) when func returns 1.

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

struct HashElement_140B93D30
{
    Link_140B937E0 tLink;                       // 0x00
    void* pValue;                               // 0x18
    unsigned long long nKeyLength;              // 0x20
    char aKey[1];                               // 0x28
};

struct Hash_140B93D30
{
    List_140B937E0* pTable;                     // 0x00
    unsigned long long (*pfnHash)(void* pKey, unsigned long long nKeyLength, unsigned long long nSlots);   // 0x08
    unsigned long long (*pfnCompare)(void* pKey1, unsigned long long nKeyLength1, void* pKey2, unsigned long long nKeyLength2);   // 0x10
    void (*pfnDestroy)(void* pValue);           // 0x18
    int nSlots;                                 // 0x20
    unsigned long long nSize;                   // 0x28
};


struct HashIterator
{
    Hash_140B93D30* pHash;
    int nSlotIndex;
    Link_140B937E0* pCurrent;
};

struct ConnCache
{
    Hash_140B93D30 tHash;                       // 0x00
    unsigned long long nConnections;            // 0x30
};

struct ConnectBundle
{
    int nMultiuse;                              // 0x00
    unsigned long long nConnections;            // 0x08
    List_140B937E0 tConnList;                   // 0x10
};

struct ConnectData
{
    char pad000[0x7c8];
    ConnectBundle* pBundle;                     // 0x7c8
};

struct Easy;
struct Share
{
    unsigned int nMagic;                        // 0x00
    unsigned int nSpecifier;                    // 0x04
    unsigned int nDirty;                        // 0x08
    void (*pfnLock)(Easy* pEasy, int nData, int nAccess, void* pClient);   // 0x10
    void (*pfnUnlock)(Easy* pEasy, int nData, void* pClient);   // 0x18
    void* pClient;                              // 0x20
};

struct Easy
{
    char pad000[0xe8];
    Share* pShare;                              // 0x0e8
    char pad0F0[0xcc0 - 0xf0];
    ConnCache* pConnCache;                      // 0xcc0
};

enum { CURL_LOCK_DATA_CONNECT = 5, CURL_LOCK_ACCESS_SINGLE = 2 };

static inline int Curl_share_lock(Easy* data, int type, int accesstype)
{
    Share* share = data->pShare;
    if (share == nullptr)
        return 4;
    if (share->nSpecifier & (1 << type))
    {
        if (share->pfnLock)
            share->pfnLock(data, type, accesstype, share->pClient);
    }
    return 0;
}

static inline int Curl_share_unlock(Easy* data, int type)
{
    Share* share = data->pShare;
    if (share == nullptr)
        return 4;
    if (share->nSpecifier & (1 << type))
    {
        if (share->pfnUnlock)
            share->pfnUnlock(data, type, share->pClient);
    }
    return 0;
}

static inline void Curl_hash_start_iterate(Hash_140B93D30* hash, HashIterator* iter)
{
    iter->pHash = hash;
    iter->nSlotIndex = 0;
    iter->pCurrent = nullptr;
}

static inline HashElement_140B93D30* Curl_hash_next_element(HashIterator* iter)
{
    Hash_140B93D30* h = iter->pHash;
    if (iter->pCurrent)
        iter->pCurrent = iter->pCurrent->pNext;
    if (!iter->pCurrent)
    {
        int i;
        for (i = iter->nSlotIndex; i < h->nSlots; i++)
        {
            if (h->pTable[i].pHead)
            {
                iter->pCurrent = h->pTable[i].pHead;
                iter->nSlotIndex = i + 1;
                break;
            }
        }
    }
    if (iter->pCurrent)
    {
        HashElement_140B93D30* he = (HashElement_140B93D30*)iter->pCurrent->pOwner;
        return he;
    }
    iter->pCurrent = nullptr;
    return nullptr;
}

// 0x0000000140B8F6E0
bool sub_0000000140B8F6E0(Easy* data, ConnCache* connc, void* param, int (*func)(Easy* data, ConnectData* conn, void* param))
{
    HashIterator iter;
    Link_140B937E0* curr;
    HashElement_140B93D30* he;

    if (!connc)
        return false;

    if (data->pShare)
        Curl_share_lock(data, CURL_LOCK_DATA_CONNECT, CURL_LOCK_ACCESS_SINGLE);
    Curl_hash_start_iterate(&connc->tHash, &iter);

    he = Curl_hash_next_element(&iter);
    while (he)
    {
        ConnectBundle* bundle;

        bundle = (ConnectBundle*)he->pValue;
        he = Curl_hash_next_element(&iter);

        curr = bundle->tConnList.pHead;
        while (curr)
        {
            ConnectData* conn = (ConnectData*)curr->pOwner;
            curr = curr->pNext;

            if (1 == func(data, conn, param))
            {
                if (data->pShare)
                    Curl_share_unlock(data, CURL_LOCK_DATA_CONNECT);
                return true;
            }
        }
    }
    if (data->pShare)
        Curl_share_unlock(data, CURL_LOCK_DATA_CONNECT);
    return false;
}
