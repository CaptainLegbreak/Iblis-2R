// Finds the value stored for an account id in a chained hash map, inserting a zeroed one when the id is missing.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern void* g_00000001417CBD98[];   // 0x00000001417CBD98

struct Message_0000000141175800
{
    unsigned char head[8];
    unsigned char internal_metadata[8];
    unsigned int has_bits;
    unsigned char pad_14[4];
    unsigned int f_18;
    void MergeFrom(const Message_0000000141175800& from);   // 0x0000000141175800
};

struct Value_141145E00
{
    long long n00;                          // 0x00
    long long n08;                          // 0x08
    int n10;                                // 0x10
};

struct Node_141145E00
{
    Node_141145E00* pNext;                  // 0x00
    void* pKeyVtbl;                         // 0x08
    void* pKeyMetadata;                     // 0x10
    unsigned int nKeyHasBits;               // 0x18
    unsigned int nKeyCachedSize;            // 0x1C
    unsigned int nKeyId;                    // 0x20
    Value_141145E00 tValue;                 // 0x28
};

struct Map_141145E00
{
    unsigned long long nBuckets;            // 0x00
    Node_141145E00** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k + 0x9E3779B9;
    }

    Value_141145E00* Get(const Message_0000000141175800& tKey);
};

void sub_0000000141135540(Map_141145E00* pMap, unsigned long long nBuckets);   // 0x0000000141135540

// 0x0000000141145E00
Value_141145E00* Map_141145E00::Get(const Message_0000000141175800& tKey)
{
    if (!ppBuckets)
        sub_0000000141135540(this, nBuckets);
    const unsigned int nId = tKey.f_18;
    Node_141145E00** ppHead = &ppBuckets[Hash(nId) & (nBuckets - 1)];
    Node_141145E00** ppSlot = ppHead;
    for (Node_141145E00* pNode = *ppSlot; pNode && nId != pNode->nKeyId; pNode = pNode->pNext)
        ppSlot = &pNode->pNext;
    if (*ppSlot)
        return &(*ppSlot)->tValue;

    Node_141145E00* pNode = (Node_141145E00*)sub_0000000140BB4BD0()->Allocate(sizeof(Node_141145E00), 0x10);
    pNode->pNext = *ppHead;
    pNode->pKeyVtbl = g_00000001417CBD98;
    pNode->pKeyMetadata = nullptr;
    pNode->nKeyHasBits = 0;
    pNode->nKeyCachedSize = 0;
    pNode->nKeyId = 0;
    ((Message_0000000141175800*)&pNode->pKeyVtbl)->MergeFrom(tKey);
    pNode->tValue.n00 = 0;
    pNode->tValue.n08 = 0;
    pNode->tValue.n10 = 0;
    *ppHead = pNode;
    ++nSize;
    if ((float)nSize / (float)nBuckets > fMaxLoad)
        sub_0000000141135540(this, nBuckets * 2);
    return &pNode->tValue;
}
