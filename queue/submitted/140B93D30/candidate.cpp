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

void sub_0000000140B937E0(List_140B937E0* pList, Link_140B937E0* pLink, void* pContext);   // 0x0000000140B937E0

// libcurl's Curl_hash_element.
struct HashElement_140B93D30
{
    Link_140B937E0 tLink;                       // 0x00
    void* pValue;                               // 0x18
    unsigned long long nKeyLength;              // 0x20
    char aKey[1];                               // 0x28
};

// libcurl's Curl_hash.
struct Hash_140B93D30
{
    List_140B937E0* pTable;                     // 0x00
    unsigned long long (*pfnHash)(void* pKey, unsigned long long nKeyLength, unsigned long long nSlots);   // 0x08
    unsigned long long (*pfnCompare)(void* pKey1, unsigned long long nKeyLength1, void* pKey2, unsigned long long nKeyLength2);   // 0x10
    void (*pfnDestroy)(void* pValue);           // 0x18
    int nSlots;                                 // 0x20
    unsigned long long nSize;                   // 0x28
};

// libcurl's Curl_hash_delete: removes the entry for a key; 0 when found, 1 when not.
// 0x140B93D30
int sub_0000000140B93D30(Hash_140B93D30* pHash, void* pKey, unsigned long long nKeyLength)
{
    Link_140B937E0* pLink;
    List_140B937E0* pList = &pHash->pTable[pHash->pfnHash(pKey, nKeyLength, pHash->nSlots)];
    for (pLink = pList->pHead; pLink; pLink = pLink->pNext)
    {
        HashElement_140B93D30* pElement = (HashElement_140B93D30*)pLink->pOwner;
        if (pHash->pfnCompare(pElement->aKey, pElement->nKeyLength, pKey, nKeyLength))
        {
            sub_0000000140B937E0(pList, pLink, pHash);
            --pHash->nSize;
            return 0;
        }
    }
    return 1;
}
