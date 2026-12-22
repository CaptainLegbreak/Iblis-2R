using U64 = unsigned long long;

struct Node_140518110
{
    Node_140518110* pNext;                      // 0x00
};
struct Iterator_140518110
{
    Node_140518110* pNode;                      // 0x00
    Node_140518110** ppBucket;                  // 0x08
    Node_140518110** ppEnd;                     // 0x10

    Iterator_140518110() {}
    bool operator!=(const Iterator_140518110& t) const { return pNode != t.pNode; }
    Iterator_140518110(Node_140518110* p, Node_140518110** pp, Node_140518110** ppE) : pNode(p), ppBucket(pp), ppEnd(ppE) {}
};

// A map node: u64 key and an int count.
struct Entry_1404F0290 : Node_140518110
{
    U64 nKey;                                   // 0x08
    int nCount;                                 // 0x10
};

inline U64 Hash_1404F0290(U64 x)
{
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

struct Map_140518110
{
    U64 nBuckets;                               // 0x00
    Node_140518110** ppBuckets;                 // 0x08
    U64 nCount;                                 // 0x10

    Iterator_140518110 End()
    {
        return Iterator_140518110(nullptr, ppBuckets + nBuckets, ppBuckets + nBuckets);
    }
    Iterator_140518110 Find(U64 nKey)
    {
        if (!ppBuckets)
            return End();
        Node_140518110** ppBucket = &ppBuckets[Hash_1404F0290(nKey) & (nBuckets - 1)];
        Node_140518110** ppLink = ppBucket;
        for (Node_140518110* pNode = *ppLink; pNode; pNode = pNode->pNext)
        {
            if (nKey == static_cast<Entry_1404F0290*>(pNode)->nKey)
                break;
            ppLink = &pNode->pNext;
        }
        return Iterator_140518110(*ppLink, ppBucket, ppBuckets + nBuckets);
    }
    Iterator_140518110 Erase(Iterator_140518110 tWhere);
};

struct Owner_1404F0290
{
    char pad0x00[0x0C];
    int nState;                                 // 0x0C
    void* p10;                                  // 0x10
    void* p18;                                  // 0x18
    char pad0x20[0x38 - 0x20];
    Map_140518110 tCounts;                      // 0x38

    bool IsBusy() const
    {
        int n = nState;
        if (n == 1)
            return true;
        void* p = nullptr;
        if (n == 3)
            p = p10;
        else if (n == 2)
            p = p18;
        return p != nullptr;
    }
    void sub_00000001404F0290(U64 nKey, void* pValue);
};

// In state 2 with nothing held, takes pValue when the key's entry has a count of one, dropping that entry.
// 0x00000001404F0290
void Owner_1404F0290::sub_00000001404F0290(U64 nKey, void* pValue)
{
    if (IsBusy())
        return;
    if (!pValue || nState != 2)
        return;
    Iterator_140518110 tIt = tCounts.Find(nKey);
    if (tIt != tCounts.End() && static_cast<Entry_1404F0290*>(tIt.pNode)->nCount == 1)
    {
        tCounts.Erase(tIt);
        p18 = pValue;
    }
}
