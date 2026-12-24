// Looks up a pointer key in a hash map (fmix64 hash, chained buckets) and returns the address of the found value's
// member at +0x40, or null.
struct Value_00000001410C1410
{
    char _unk00[0x40];
    char tMember;                           // 0x40
};

struct Node_00000001410C1410
{
    Node_00000001410C1410* pNext;           // 0x00
    unsigned long long nKey;                // 0x08
    Value_00000001410C1410* pValue;         // 0x10
};

struct Map_00000001410C1410
{
    unsigned long long nBuckets;            // 0x00
    Node_00000001410C1410** ppBuckets;      // 0x08
};

static __forceinline Node_00000001410C1410** FindLink_00000001410C1410(const Map_00000001410C1410* pMap, Node_00000001410C1410** ppBuckets, unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    Node_00000001410C1410** ppLink = &ppBuckets[nHash & (pMap->nBuckets - 1)];
    for (Node_00000001410C1410* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
    }
    return ppLink;
}

// 0x00000001410C1410
static __declspec(noinline) void* sub_00000001410C1410(const Map_00000001410C1410* pMap, unsigned long long nKey)
{
    Node_00000001410C1410** ppBuckets = pMap->ppBuckets;
    if (!ppBuckets)
        return 0;
    Node_00000001410C1410* pNode = *FindLink_00000001410C1410(pMap, ppBuckets, nKey);
    if (!pNode)
        return 0;
    return &pNode->pValue->tMember;
}

struct Context_141097C60
{
    char pad000[0x2C0];
    unsigned int nId;                       // 0x2C0
};

// The lambda's captures.
struct Closure_141097C60
{
    void* p00;                              // 0x00
    Context_141097C60* pContext;            // 0x08
    unsigned long long* pKey;               // 0x10
    bool* pFound;                           // 0x18
};

static inline Node_00000001410C1410* Find_141097C60(const Map_00000001410C1410* pMap, unsigned long long nKey)
{
    Node_00000001410C1410** ppBuckets = pMap->ppBuckets;
    if (!ppBuckets)
        return 0;
    return *FindLink_00000001410C1410(pMap, ppBuckets, nKey);
}

// Clears *pFound unless the map stored for the context's id holds a non-null value under the key.
// 0x0000000141097C60
void sub_0000000141097C60(Closure_141097C60* pThis, const Map_00000001410C1410* pMaps)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [=]() mutable -> void
    {
        const Map_00000001410C1410* pMap = (const Map_00000001410C1410*)sub_00000001410C1410(pMaps, pThis->pContext->nId);
        if (pMap)
        {
            Node_00000001410C1410* pNode = Find_141097C60(pMap, *pThis->pKey);
            if (pNode && pNode->pValue)
                return;
        }
        *pThis->pFound = false;
    }();
}
