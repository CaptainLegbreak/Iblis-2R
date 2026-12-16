// Looks the record's 16-bit id up in the object's hash map and returns the stored value, or 0.
struct Node_1403CF520
{
    Node_1403CF520* pNext;                      // 0x00
    short nKey;                                 // 0x08
    char pad0A[2];
    int nValue;                                 // 0x0C
};

struct Map_1403CF520
{
    unsigned long long nBuckets;                // 0x00
    Node_1403CF520** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1403CF520* Find(long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_1403CF520** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1403CF520* pNode = *ppSlot; pNode && (short)nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

struct Record_1403CF520
{
    char pad00[4];
    short nId;                                  // 0x04
};

struct Object_1403CF520
{
    char pad00000[0x19008];
    Map_1403CF520 tMap;                         // 0x19008
};

// 0x00000001403CF520
int sub_00000001403CF520(Object_1403CF520* pThis, Record_1403CF520* pRecord)
{
    Node_1403CF520* pNode = pThis->tMap.Find(pRecord->nId);
    if (!pNode)
        return 0;
    return pNode->nValue;
}
