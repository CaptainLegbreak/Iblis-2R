struct HashNode_1404C3AB0
{
    HashNode_1404C3AB0* pNext;      // 0x00
    unsigned short wKey;            // 0x08
};

struct HashTable_1404C3AB0
{
    unsigned long long nBuckets;    // 0x00
    HashNode_1404C3AB0** ppBuckets; // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    HashNode_1404C3AB0* Find(unsigned short wKey) const
    {
        if (!ppBuckets)
            return nullptr;
        HashNode_1404C3AB0** ppSlot = &ppBuckets[Hash(wKey) & (nBuckets - 1)];
        for (HashNode_1404C3AB0* pNode = *ppSlot; pNode && wKey != pNode->wKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

extern bool g_0000000141EDB11E;                  // 0x0000000141EDB11E
extern HashTable_1404C3AB0 g_00000001419F95F0;   // 0x00000001419F95F0
extern HashTable_1404C3AB0 g_00000001419F9610;   // 0x00000001419F9610

// 0x00000001404C3AB0
bool sub_00000001404C3AB0(unsigned short wKey)
{
    const HashTable_1404C3AB0* pTable = g_0000000141EDB11E ? &g_00000001419F9610 : &g_00000001419F95F0;
    return pTable->Find(wKey) != nullptr;
}
