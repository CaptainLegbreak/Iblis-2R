// Looks up a pointer key in a hash map (fmix64 hash, chained buckets) and returns the address of the found value's
// member at +0x40, or null.
struct Value_0000000141145A50
{
    char _unk00[0x40];
    char tMember;                           // 0x40
};

struct Node_0000000141145A50
{
    Node_0000000141145A50* pNext;           // 0x00
    unsigned long long nKey;                // 0x08
    Value_0000000141145A50* pValue;         // 0x10
};

struct Map_0000000141145A50
{
    unsigned long long nBuckets;            // 0x00
    Node_0000000141145A50** ppBuckets;      // 0x08
};

static __forceinline Node_0000000141145A50** FindLink_0000000141145A50(const Map_0000000141145A50* pMap, Node_0000000141145A50** ppBuckets, unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    Node_0000000141145A50** ppLink = &ppBuckets[nHash & (pMap->nBuckets - 1)];
    for (Node_0000000141145A50* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
    }
    return ppLink;
}

// 0x0000000141145A50
static __declspec(noinline) void* sub_0000000141145A50(const Map_0000000141145A50* pMap, unsigned long long nKey)
{
    Node_0000000141145A50** ppBuckets = pMap->ppBuckets;
    if (!ppBuckets)
        return 0;
    Node_0000000141145A50* pNode = *FindLink_0000000141145A50(pMap, ppBuckets, nKey);
    if (!pNode)
        return 0;
    return &pNode->pValue->tMember;
}

struct Context_14111C350
{
    char pad000[0x2C0];
    unsigned int nId;                       // 0x2C0
};

// The lambda's captures.
struct Closure_14111C350
{
    void* p00;                              // 0x00
    Context_14111C350* pContext;            // 0x08
    unsigned long long* pKey;               // 0x10
    bool* pFound;                           // 0x18
};

static inline Node_0000000141145A50* Find_14111C350(const Map_0000000141145A50* pMap, unsigned long long nKey)
{
    Node_0000000141145A50** ppBuckets = pMap->ppBuckets;
    if (!ppBuckets)
        return 0;
    return *FindLink_0000000141145A50(pMap, ppBuckets, nKey);
}

// Clears *pFound unless the map stored for the context's id holds a non-null value under the key.
// 0x000000014111C350
void sub_000000014111C350(Closure_14111C350* pThis, const Map_0000000141145A50* pMaps)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [=]() mutable -> void
    {
        const Map_0000000141145A50* pMap = (const Map_0000000141145A50*)sub_0000000141145A50(pMaps, pThis->pContext->nId);
        if (pMap)
        {
            Node_0000000141145A50* pNode = Find_14111C350(pMap, *pThis->pKey);
            if (pNode && pNode->pValue)
                return;
        }
        *pThis->pFound = false;
    }();
}
