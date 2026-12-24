#include <string.h>

unsigned long long sub_000000014005F960(const char* pData, unsigned long long nSize);   // 0x000000014005F960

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

extern unsigned long long g_00000001418F7778;   // 0x00000001418F7778
extern Node_1400F1F90** g_00000001418F7780;     // 0x00000001418F7780

// A run of characters that it does not own.
struct StringView_1400F1F90
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

static inline int Compare(const char* pLeft, unsigned long long nLeft, const String_1400357E0& tRight)
{
    unsigned long long nCount = tRight.nSize < nLeft ? tRight.nSize : nLeft;
    if (nCount)
    {
        int nResult = memcmp(pLeft, tRight.pData, nCount);
        if (nResult)
            return nResult;
    }
    return (int)(nLeft - tRight.nSize);
}

struct Table_1400F1F90
{
    unsigned long long Hash(const char* pData, unsigned long long nSize) const
    {
        return sub_000000014005F960(pData, nSize);
    }

    Iterator_1400F1F90 Find(const StringView_1400F1F90& tKey) const;
};

// Finds the key in the global table; the iterator's node is null when it is missing.
// 0x00000001400F1F90
Iterator_1400F1F90 Table_1400F1F90::Find(const StringView_1400F1F90& tKey) const
{
    Iterator_1400F1F90 tResult;
    Node_1400F1F90** ppBuckets = g_00000001418F7780;
    if (!ppBuckets)
    {
        tResult.pNode = 0;
        tResult.ppBucket = &ppBuckets[g_00000001418F7778];
        tResult.ppEnd = &ppBuckets[g_00000001418F7778];
        return tResult;
    }

    const char* pKey = tKey.pData;
    unsigned long long nKey = tKey.nSize;
    unsigned long long nHash = Hash(pKey, nKey);
    Node_1400F1F90** ppSlot = &ppBuckets[nHash & (g_00000001418F7778 - 1)];
    Node_1400F1F90** ppLink = ppSlot;
    for (Node_1400F1F90* pNode = *ppLink; pNode && Compare(pKey, nKey, pNode->tKey); pNode = pNode->pNext)
        ppLink = &pNode->pNext;
    tResult.pNode = *ppLink;
    tResult.ppBucket = tResult.pNode ? ppSlot : &ppBuckets[g_00000001418F7778];
    tResult.ppEnd = &ppBuckets[g_00000001418F7778];
    return tResult;
}
