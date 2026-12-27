#include <string.h>

unsigned long long sub_000000014005F960(const void* pKey, unsigned long long nKeyLength);   // 0x000000014005F960

// String with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};

struct Node_1400F1F90
{
    Node_1400F1F90* pNext;                  // 0x00
    String_1400357E0 tKey;                  // 0x08
};

// Position in the table: the node, its bucket and the end of the buckets.
struct Iterator_1400F1F90
{
    Node_1400F1F90* pNode;                  // 0x00
    Node_1400F1F90** ppBucket;              // 0x08
    Node_1400F1F90** ppEnd;                 // 0x10
};

// A run of characters that it does not own.
struct StringView_1400F1F90
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct BlzHashTable
{
    unsigned long long nBucketCount;        // 0x00
    Node_1400F1F90** ppBuckets;             // 0x08

    Iterator_1400F1F90 Find(const StringView_1400F1F90& tKey) const;
};
extern BlzHashTable g_00000001418F7778;   // 0x00000001418F7778

static inline int Compare(const char* pLeft, unsigned long long nLeft, const String_1400357E0& tRight)
{
    const unsigned long long nRight = tRight.nSize;
    const unsigned long long nCount = nRight >= nLeft ? nLeft : nRight;
    if (nCount)
    {
        const int nResult = memcmp(pLeft, tRight.pData, nCount);
        if (nResult)
            return nResult;
    }
    const int nResult = (int)nLeft - (int)tRight.nSize;
    return nResult;
}

// Finds the key in the global table; the iterator's node is null when it is missing.
// 0x00000001400F1F90
Iterator_1400F1F90 BlzHashTable::Find(const StringView_1400F1F90& tKey) const
{
    // The linker replaced `this` by the one table that every caller passes; the register is still stored at entry.
    const BlzHashTable* pThis = this;
    pThis = &g_00000001418F7778;
    Node_1400F1F90** const ppAll = pThis->ppBuckets;
    Iterator_1400F1F90 t;
    if (!ppAll)
    {
        Node_1400F1F90** const p = ppAll + pThis->nBucketCount;
        t.pNode = nullptr;
        t.ppBucket = p;
        t.ppEnd = p;
        return t;
    }

    const char* const pKey = tKey.pData;
    const unsigned long long nKey = tKey.nSize;
    unsigned long long nHash = sub_000000014005F960(pKey, nKey);
    nHash &= pThis->nBucketCount - 1;
    Node_1400F1F90* const pFirst = ppAll[nHash];
    Node_1400F1F90** ppSlot = &ppAll[nHash];
    Node_1400F1F90** ppLink = ppSlot;
    for (Node_1400F1F90* pNode = pFirst; pNode; pNode = pNode->pNext)
    {
        if (Compare(pKey, nKey, pNode->tKey) == 0)
            break;
        ppLink = &pNode->pNext;
    }
    Node_1400F1F90* const pFound = *ppLink;
    if (!pFound)
        ppSlot = ppAll + pThis->nBucketCount;
    t.pNode = pFound;
    t.ppEnd = ppAll + pThis->nBucketCount;
    t.ppBucket = ppSlot;
    return t;
}
