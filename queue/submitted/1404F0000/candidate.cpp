struct sub_00000001404EFC40_Base;
void sub_00000001404EE360(sub_00000001404EFC40_Base* pBase);   // 0x00000001404EE360

struct Node_1404F0000
{
    Node_1404F0000* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    char pad10[8];
    int nValue;                             // 0x18
};

inline unsigned long long Hash_1404F0000(unsigned long long x)
{
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

inline Node_1404F0000** FindLink_1404F0000(Node_1404F0000** link, unsigned long long key)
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

struct Map_1404F0000
{
    unsigned long long nBucketCount;        // 0x00
    Node_1404F0000** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10

    Node_1404F0000** Bucket(unsigned long long key) { return &ppBuckets[Hash_1404F0000(key) & (nBucketCount - 1)]; }
    Node_1404F0000* Find(unsigned long long key)
    {
        if (!ppBuckets)
            return nullptr;
        return *FindLink_1404F0000(Bucket(key), key);
    }
};

struct Target_1404F0000
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Notify(int nValue);        // 0x30
    char pad08[0x20040 - 0x08];
    Map_1404F0000 tValues;                // 0x20040
};

struct Owner_1404F0000
{
    char pad0x00[0x0C];
    int nState;                             // 0x0C
    void* p10;                              // 0x10
    void* pHolder;                          // 0x18
    char pad0x20[0x20320 - 0x20];
    Target_1404F0000* pTarget;              // 0x20320

    void sub_00000001404F0000(unsigned long long nKey);
};

// In state 2, restarts the object (through its base 8 bytes below) when the key is its holder; otherwise passes the
// key's value to the target.
// 0x00000001404F0000
void Owner_1404F0000::sub_00000001404F0000(unsigned long long nKey)
{
    if (nState == 2 && pHolder == (void*)nKey && nKey)
    {
        sub_00000001404EE360((sub_00000001404EFC40_Base*)((char*)this - 8));
        return;
    }
    Target_1404F0000* p = pTarget;
    Node_1404F0000* pNode = p->tValues.Find(nKey);
    if (pNode)
        p->Notify(pNode->nValue);
}
