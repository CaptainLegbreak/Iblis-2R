// libcurl Curl_conncache_remove_conn: takes a connection out of its bundle, drops the bundle from the
// connection cache's hash when it is empty, and counts the connection out, under the share lock if asked.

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

void sub_0000000140B937E0(List_140B937E0* pList, Link_140B937E0* pLink, void* pContext);   // 0x0000000140B937E0
int sub_0000000140B93D30(Hash_140B93D30* pHash, void* pKey, unsigned long long nKeyLength);   // 0x0000000140B93D30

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

static inline int bundle_remove_conn(ConnectBundle* bundle, ConnectData* conn)
{
    Link_140B937E0* curr = bundle->tConnList.pHead;
    while (curr)
    {
        if (curr->pOwner == conn)
        {
            sub_0000000140B937E0(&bundle->tConnList, curr, nullptr);
            bundle->nConnections--;
            conn->pBundle = nullptr;
            return 1;
        }
        curr = curr->pNext;
    }
    return 0;
}

static inline void conncache_remove_bundle(ConnCache* connc, ConnectBundle* bundle)
{
    HashIterator iter;
    HashElement_140B93D30* he;
    if (!connc)
        return;
    Curl_hash_start_iterate(&connc->tHash, &iter);
    he = Curl_hash_next_element(&iter);
    while (he)
    {
        if (he->pValue == bundle)
        {
            sub_0000000140B93D30(&connc->tHash, he->aKey, he->nKeyLength);
            return;
        }
        he = Curl_hash_next_element(&iter);
    }
}

// 0x0000000140B8F4F0
void sub_0000000140B8F4F0(Easy* data, ConnectData* conn, bool lock)
{
    ConnectBundle* bundle = conn->pBundle;
    ConnCache* connc = data->pConnCache;
    if (bundle)
    {
        if (lock)
        {
            if (data->pShare)
                Curl_share_lock(data, CURL_LOCK_DATA_CONNECT, CURL_LOCK_ACCESS_SINGLE);
        }
        bundle_remove_conn(bundle, conn);
        if (bundle->nConnections == 0)
            conncache_remove_bundle(connc, bundle);
        conn->pBundle = nullptr;
        if (connc)
            connc->nConnections--;
        if (lock)
        {
            if (data->pShare)
                Curl_share_unlock(data, CURL_LOCK_DATA_CONNECT);
        }
    }
}
