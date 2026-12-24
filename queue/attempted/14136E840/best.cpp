#include <initializer_list>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct AllocatorSlots
{
    void* pfSlot0;
    void* (*pfAllocate)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
};
// Reads the slot first, then calls it.
inline void* Allocate16(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorSlots**>(pAllocator))->pfAllocate;
    return pfAllocate(pAllocator, nSize, 16);
}
// A key made of two ints, and the text that belongs to it.
struct TextPair_14136E840
{
    long long nKey;                         // 0x00
    const char* szText;                     // 0x08
};
struct Node_14136E840
{
    Node_14136E840* pNext;                  // 0x00
    TextPair_14136E840 tPair;                // 0x08
};
struct BlzHashTable;
void sub_0000000141372400(BlzHashTable* pUnused, unsigned long long nRequested);   // 0x0000000141372400
inline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}
inline Node_14136E840** FindLink(Node_14136E840** ppLink, const long long& nKey)
{
    for (Node_14136E840* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->tPair.nKey)
            break;
        ppLink = &pNode->pNext;
    }
    return ppLink;
}
struct BlzHashTable
{
    unsigned long long nBucketCount;        // 0x00
    Node_14136E840** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    // Adds a pair unless its key is there. The table grows when it gets too full.
    void Insert(const TextPair_14136E840& tPair)
    {
        const unsigned long long nHash = HashKey(tPair.nKey);
        if (!ppBuckets)
            sub_0000000141372400(nullptr, nBucketCount);
        Node_14136E840** ppLink = FindLink(&ppBuckets[nHash & (nBucketCount - 1)], tPair.nKey);
        if (*ppLink)
            return;
        Node_14136E840* pNode = (Node_14136E840*)Allocate16(sizeof(Node_14136E840));
        pNode->pNext = nullptr;
        pNode->tPair = tPair;
        *ppLink = pNode;
        ++nSize;
        if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
            sub_0000000141372400(nullptr, nBucketCount * 2);
    }
    BlzHashTable(std::initializer_list<TextPair_14136E840> tPairs)
        : nBucketCount(8), ppBuckets(nullptr), nSize(0), fMaxLoadFactor(1.0f)
    {
        for (const TextPair_14136E840& tPair : tPairs)
            Insert(tPair);
    }
    ~BlzHashTable();   // 0x0000000140085E30
    // The node with this key, or null.
    const Node_14136E840* Find(long long nKey) const
    {
        if (!ppBuckets)
            return nullptr;
        return *FindLink(&ppBuckets[HashKey(nKey) & (nBucketCount - 1)], nKey);
    }
};

// The text for a key, or an empty string.
// 0x000000014136E840
const char* sub_000000014136E840(long long nKey)
{
    static BlzHashTable tTexts({ { 0x300000046, "" }, { 0x300000047, "" }, { 0x300000048, "" }, { 0x300000049, "" }, { 0x30000004A, "" }, { 0x30000004B, "" }, { 0x30000004C, "" }, { 0x300000053, "" }, { 0x300000050, "" }, { 0x300000051, "" }, { 0x300000052, "" } });   // 0x00000001426220C8
    const Node_14136E840* pNode = tTexts.Find(nKey);
    return pNode ? pNode->tPair.szText : "";
}
