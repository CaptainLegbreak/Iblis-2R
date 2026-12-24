struct HashNode_140477BD0
{
    HashNode_140477BD0* pNext;      // 0x00
    unsigned short wKey;            // 0x08
};

struct HashTable_140477BD0
{
    unsigned long long nBuckets;    // 0x00
    HashNode_140477BD0** ppBuckets; // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    HashNode_140477BD0* Find(unsigned short wKey) const
    {
        if (!ppBuckets)
            return nullptr;
        HashNode_140477BD0** ppSlot = &ppBuckets[Hash(wKey) & (nBuckets - 1)];
        for (HashNode_140477BD0* pNode = *ppSlot; pNode && wKey != pNode->wKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

extern bool g_0000000141DEBF76;                  // 0x0000000141DEBF76
extern HashTable_140477BD0 g_000000014190A400;   // 0x000000014190A400
extern HashTable_140477BD0 g_000000014190A420;   // 0x000000014190A420

// A table entry that carries a value after the shared node header.
struct ValueNode_140477C70
{
    HashNode_140477BD0 tNode;       // 0x00
    char pad10[0x18 - 0x10];
    void* pValue;                   // 0x18
};

// 0x0000000140477C70
void* sub_0000000140477C70(unsigned short wKey, void* pDefault)
{
    const HashTable_140477BD0* pTable = g_0000000141DEBF76 ? &g_000000014190A420 : &g_000000014190A400;
    ValueNode_140477C70* pNode = (ValueNode_140477C70*)pTable->Find(wKey);
    return pNode ? pNode->pValue : pDefault;
}
