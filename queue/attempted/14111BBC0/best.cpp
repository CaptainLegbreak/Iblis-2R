struct Node_000000014111BBC0
{
    Node_000000014111BBC0* pNext;           // 0x00
    unsigned long long nKey;                // 0x08
};

struct Set_000000014111BBC0
{
    unsigned long long nBuckets;            // 0x00
    Node_000000014111BBC0** ppBuckets;      // 0x08
};

struct Node_0000000141119120
{
    Node_0000000141119120* pNext;   // 0x00
    unsigned long long nKey;        // 0x08
    void* pValue;                   // 0x10
};

struct HashMap_0000000141119120
{
    unsigned long long nBuckets;               // 0x00  a power of two
    Node_0000000141119120** ppBuckets;         // 0x08
};

inline unsigned long long Mix_0000000141119120(unsigned long long n)
{
    n ^= n >> 33;
    n *= 0xFF51AFD7ED558CCDull;
    n ^= n >> 33;
    n *= 0xC4CEB9FE1A85EC53ull;
    n ^= n >> 33;
    return n;
}

// Looks a key up in a chained hash map keyed by a 64-bit value; returns the stored value, or null.
namespace
{
    // The lookup's body is here so the caller sees which registers it leaves alone.
    // 0x0000000141119120
    __declspec(noinline) void* sub_0000000141119120(HashMap_0000000141119120* pMap, unsigned long long nKey)
{
    if (!pMap->ppBuckets)
        return nullptr;
    Node_0000000141119120** ppLink = &pMap->ppBuckets[Mix_0000000141119120(nKey) & (pMap->nBuckets - 1)];
    for (Node_0000000141119120* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
    }
    Node_0000000141119120* pFound = *ppLink;
    return pFound ? pFound->pValue : nullptr;
}
}


inline unsigned long long Mix_000000014111BBC0(unsigned long long nValue)
{
    nValue ^= nValue >> 33;
    nValue *= 0xFF51AFD7ED558CCDull;
    nValue ^= nValue >> 33;
    nValue *= 0xC4CEB9FE1A85EC53ull;
    nValue ^= nValue >> 33;
    return nValue;
}

inline Node_000000014111BBC0* Find_000000014111BBC0(const Set_000000014111BBC0* pSet, unsigned long long nKey)
{
    if (!pSet->ppBuckets)
        return nullptr;
    Node_000000014111BBC0** ppSlot = &pSet->ppBuckets[Mix_000000014111BBC0(nKey) & (pSet->nBuckets - 1)];
    while (*ppSlot && (*ppSlot)->nKey != nKey)
        ppSlot = &(*ppSlot)->pNext;
    return *ppSlot;
}

struct Owner_000000014111BBC0
{
    char aUnk000[0x2C0];
    unsigned int nSetId;                    // 0x2C0
};

struct Query_000000014111BBC0
{
    char aUnk00[0x18];
    unsigned int nKey;                      // 0x18
};

struct Check_000000014111BBC0
{
    void* pVtbl;                            // 0x00
    Owner_000000014111BBC0* pOwner;         // 0x08
    bool* pResult;                          // 0x10
    Query_000000014111BBC0* pQuery;         // 0x18
};

// Looks the query's key up in the owner's set from the source and stores whether it is present.
// 0x000000014111BBC0
void sub_000000014111BBC0(Check_000000014111BBC0* pThis, HashMap_0000000141119120* pSource)
{
    Set_000000014111BBC0* pSet = static_cast<Set_000000014111BBC0*>(sub_0000000141119120(pSource, pThis->pOwner->nSetId));
    if (!pSet)
        return;
    unsigned long long nKey = pThis->pQuery->nKey;
    *pThis->pResult = Find_000000014111BBC0(pSet, nKey) != nullptr;
}
