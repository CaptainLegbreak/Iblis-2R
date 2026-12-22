// A string-view-keyed hash set's operator[] for a flag: allocates the buckets on first use, finds the key's link and
// when missing inserts a node {next, key, false}, then grows past the load factor.
extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);
#pragma intrinsic(memcmp)
typedef unsigned long long uint64_t;
struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pfUnk00)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
};
struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};
DamageAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs FreeType prototype; this unit spells the record types its own way
uint64_t sub_0000000140064860(const void* key, uint64_t len);   // 0x0000000140064860
struct Set_140086D30;
void sub_0000000140086D30(Set_140086D30* pHash, unsigned long long nBuckets);   // 0x0000000140086D30

struct StringView_0000000140086090
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};

inline int Compare_14061B030(const char* pLeft, unsigned long long nLeftSize, const StringView_0000000140086090& tRight)
{
    unsigned long long nCount = tRight.nSize < nLeftSize ? tRight.nSize : nLeftSize;
    if (nCount)
    {
        int nResult = memcmp(pLeft, tRight.pData, nCount);
        if (nResult)
            return nResult;
    }
    return (int)nLeftSize - (int)tRight.nSize;
}

struct Node_14061B030
{
    Node_14061B030* pNext;                  // 0x00
    StringView_0000000140086090 tKey;       // 0x08
    bool bValue;                            // 0x18
};

struct Map_14061B030
{
    unsigned long long nBucketCount;        // 0x00
    Node_14061B030** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Node_14061B030* FindBefore(Node_14061B030* pBefore, const char* pKeyData, unsigned long long nKeySize)
    {
        Node_14061B030* pPrev = pBefore;
        Node_14061B030* pNode = pPrev->pNext;
        if (pNode)
        {
            do
            {
                if (Compare_14061B030(pKeyData, nKeySize, pNode->tKey) == 0)
                    break;
                pPrev = pNode;
                pNode = pNode->pNext;
            } while (pNode);
        }
        return pPrev;
    }
    bool Grow()
    {
        if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
        {
            sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nBucketCount * 2);
            return true;
        }
        return false;
    }
};

// 0x000000014061B030
bool* sub_000000014061B030(Map_14061B030* pMap, const StringView_0000000140086090* pKey)
{
    Node_14061B030** pp = pMap->ppBuckets;
    if (!pp)
    {
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(pMap), pMap->nBucketCount);
        pp = pMap->ppBuckets;
    }
    unsigned long long nKeySize = pKey->nSize;
    const char* pKeyData = pKey->pData;
    Node_14061B030** ppBucket = &pp[sub_0000000140064860(pKeyData, nKeySize) & (pMap->nBucketCount - 1)];
    Node_14061B030* pNode = pMap->FindBefore(reinterpret_cast<Node_14061B030*>(ppBucket), pKeyData, nKeySize)->pNext;
    if (!pNode)
    {
        DamageAllocator* pAllocator = sub_0000000140BB4BD0();
        void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
        pNode = static_cast<Node_14061B030*>(pfAlloc(pAllocator, sizeof(Node_14061B030), 16));
        pNode->pNext = *ppBucket;
        pNode->tKey.pData = pKey->pData;
        pNode->tKey.nSize = pKey->nSize;
        pNode->bValue = false;
        *ppBucket = pNode;
        ++pMap->nSize;
        pMap->Grow();
    }
    return &pNode->bValue;
}
