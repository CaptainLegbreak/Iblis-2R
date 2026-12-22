struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Node_1404EFD30
{
    Node_1404EFD30* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    int nRefs;                              // 0x10
};

inline unsigned long long Hash_1404EFD30(unsigned long long x)
{
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

inline Node_1404EFD30** FindLink_1404EFD30(Node_1404EFD30** link, unsigned long long key)
{
    auto node = *link;
    while (node)
    {
        if (key == node->nKey)
            break;
        link = &node->pNext;
        node = *link;
    }
    return link;
}

struct Map_1404EFD30
{
    unsigned long long nBucketCount;        // 0x00
    Node_1404EFD30** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10

    Node_1404EFD30** Bucket(unsigned long long key) { return &ppBuckets[Hash_1404EFD30(key) & (nBucketCount - 1)]; }
    Node_1404EFD30* Find(unsigned long long key)
    {
        if (!ppBuckets)
            return nullptr;
        return *FindLink_1404EFD30(Bucket(key), key);
    }
    void Erase(unsigned long long key)
    {
        if (!ppBuckets)
            return;
        Node_1404EFD30** link = FindLink_1404EFD30(Bucket(key), key);
        Node_1404EFD30* node = *link;
        if (node)
        {
            Node_1404EFD30* pNext = node->pNext;
            sub_0000000140BB4BD0()->Free(node);
            *link = pNext;
            --nSize;
        }
    }
};

struct Owner_1404EFD30
{
    char pad0x00[0x0C];
    int nState;                             // 0x0C
    void* p10;                              // 0x10
    char pad0x18[0x38 - 0x18];
    Map_1404EFD30 tRefs;                    // 0x38
    char pad0x50[0x2E8 - 0x50];
    bool bLocked;                           // 0x2E8

    void sub_00000001404EFD30(unsigned long long nKey);
};

// In state 3, unless locked, drops the key's entry once nothing refers to it.
// 0x00000001404EFD30
void Owner_1404EFD30::sub_00000001404EFD30(unsigned long long nKey)
{
    if (nState != 3 || !p10 || bLocked)
        return;
    Node_1404EFD30* pNode = tRefs.Find(nKey);
    if (pNode && pNode->nRefs == 0)
        tRefs.Erase(nKey);
}
