struct Node_14111BBC0
{
    Node_14111BBC0* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
};

struct Set_14111BBC0
{
    unsigned long long nBuckets;                // 0x00
    Node_14111BBC0** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    template<class T> bool Contains(const T& v) const { const unsigned long long& k = v.nId; return Find(k) != 0; }
    Node_14111BBC0* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_14111BBC0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_14111BBC0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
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

// Looks a key up in a chained hash map keyed by a 64-bit value; returns the stored value, or null. Internal here: the link
// knew which registers it leaves alone.
// 0x0000000141119120
static __declspec(noinline) void* sub_0000000141119120(HashMap_0000000141119120* pMap, unsigned long long nKey)
{
    if (!pMap->ppBuckets)
        return nullptr;
    Node_0000000141119120** ppLink = &pMap->ppBuckets[Set_14111BBC0::Hash(nKey) & (pMap->nBuckets - 1)];
    for (Node_0000000141119120* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
    }
    Node_0000000141119120* pFound = *ppLink;
    return pFound ? pFound->pValue : nullptr;
}

struct Value_14111BBC0
{
    char unk0x00[0x18];
    unsigned int nId;                       // 0x18
};

struct Config_14111BBC0
{
    char unk0x000[0x2C0];
    unsigned int nKey;                      // 0x2C0
};

struct Visitor_14111BBC0
{
    char unk0x00[8];
    Config_14111BBC0* pConfig;              // 0x08
    bool* pFound;                           // 0x10
    const Value_14111BBC0* pValue;          // 0x18

    void Visit(HashMap_0000000141119120* pSource);
};

// Reports whether the source's set for the configured key holds the value.
// 0x000000014111BBC0
void Visitor_14111BBC0::Visit(HashMap_0000000141119120* pSource)
{
    Set_14111BBC0* pSet = (Set_14111BBC0*)sub_0000000141119120(pSource, pConfig->nKey);
    if (!pSet)
        return;
    *pFound = pSet->Contains(*pValue);
}
