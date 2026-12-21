#include <string.h>

unsigned long long sub_0000000140064860(const char* pData, unsigned long long nSize);   // 0x0000000140064860

// String with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};

struct Node_140111340
{
    Node_140111340* pNext;                  // 0x00
    String_140035890 tKey;                  // 0x08
};

// Position in the table: the node, its bucket and the end of the buckets.
struct Iterator_140111340
{
    Node_140111340* pNode;                  // 0x00
    Node_140111340** ppBucket;              // 0x08
    Node_140111340** ppEnd;                 // 0x10
};

extern unsigned long long g_00000001419E6788;   // 0x00000001419E6788
extern Node_140111340** g_00000001419E6790;     // 0x00000001419E6790

// A run of characters that it does not own.
struct StringView_140111340
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

static inline int Compare(const char* pLeft, unsigned long long nLeft, const String_140035890& tRight)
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

struct Table_140111340
{
    unsigned long long Hash(const char* pData, unsigned long long nSize) const
    {
        return sub_0000000140064860(pData, nSize);
    }

    Iterator_140111340 Find(const StringView_140111340& tKey) const;
};

// Finds the key in the global table; the iterator's node is null when it is missing.
// 0x0000000140111340
Iterator_140111340 Table_140111340::Find(const StringView_140111340& tKey) const
{
    Iterator_140111340 tResult;
    Node_140111340** ppBuckets = g_00000001419E6790;
    if (!ppBuckets)
    {
        tResult.pNode = 0;
        tResult.ppBucket = &ppBuckets[g_00000001419E6788];
        tResult.ppEnd = &ppBuckets[g_00000001419E6788];
        return tResult;
    }

    const char* pKey = tKey.pData;
    unsigned long long nKey = tKey.nSize;
    unsigned long long nHash = Hash(pKey, nKey);
    Node_140111340** ppSlot = &ppBuckets[nHash & (g_00000001419E6788 - 1)];
    Node_140111340** ppLink = ppSlot;
    for (Node_140111340* pNode = *ppLink; pNode && Compare(pKey, nKey, pNode->tKey); pNode = pNode->pNext)
        ppLink = &pNode->pNext;
    tResult.pNode = *ppLink;
    tResult.ppBucket = tResult.pNode ? ppSlot : &ppBuckets[g_00000001419E6788];
    tResult.ppEnd = &ppBuckets[g_00000001419E6788];
    return tResult;
}
