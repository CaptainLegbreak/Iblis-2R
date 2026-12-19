#include <cstring>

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

typedef void* (*AllocFunc_140B7A880)(unsigned long long nSize);
extern AllocFunc_140B7A880 gpfn_0000000141998558;   // 0x0000000141998558

static HashElement_140B93D30* MakeElement_140B93BD0(void* pKey, unsigned long long nKeyLength, void* pValue)
{
    HashElement_140B93D30* pElement = (HashElement_140B93D30*)gpfn_0000000141998558(sizeof(HashElement_140B93D30) + nKeyLength);
    if (pElement)
    {
        memcpy(pElement->aKey, pKey, nKeyLength);
        pElement->nKeyLength = nKeyLength;
        pElement->pValue = pValue;
    }
    return pElement;
}

static void InsertNext_140B93BD0(List_140B937E0* pList, Link_140B937E0* pAfter, void* pOwner, Link_140B937E0* pNew)
{
    pNew->pOwner = pOwner;
    if (pList->nCount == 0)
    {
        pList->pHead = pNew;
        pList->pHead->pPrev = 0;
        pList->pHead->pNext = 0;
        pList->pTail = pNew;
    }
    else
    {
        pNew->pNext = pAfter ? pAfter->pNext : pList->pHead;
        pNew->pPrev = pAfter;
        if (!pAfter)
        {
            pList->pHead->pPrev = pNew;
            pList->pHead = pNew;
        }
        else if (pAfter->pNext)
        {
            pAfter->pNext->pPrev = pNew;
        }
        else
        {
            pList->pTail = pNew;
        }
        if (pAfter)
            pAfter->pNext = pNew;
    }
    ++pList->nCount;
}

// libcurl's Curl_hash_add: replaces any entry for the key and adds a new one; returns the value, or 0 when out of memory.
// 0x0000000140B93BD0
void* sub_0000000140B93BD0(Hash_140B93D30* pHash, void* pKey, unsigned long long nKeyLength, void* pValue)
{
    List_140B937E0* pList = &pHash->pTable[pHash->pfnHash(pKey, nKeyLength, pHash->nSlots)];
    for (Link_140B937E0* pLink = pList->pHead; pLink; pLink = pLink->pNext)
    {
        HashElement_140B93D30* pElement = (HashElement_140B93D30*)pLink->pOwner;
        if (pHash->pfnCompare(pElement->aKey, pElement->nKeyLength, pKey, nKeyLength))
        {
            sub_0000000140B937E0(pList, pLink, pHash);
            --pHash->nSize;
            break;
        }
    }
    HashElement_140B93D30* pElement = MakeElement_140B93BD0(pKey, nKeyLength, pValue);
    if (pElement)
    {
        InsertNext_140B93BD0(pList, pList->pTail, pElement, &pElement->tLink);
        ++pHash->nSize;
        return pValue;
    }
    return 0;
}
