struct sub_00000001404EFC40_Base;
void sub_00000001404EE360(sub_00000001404EFC40_Base* pBase);   // 0x00000001404EE360

struct Node_1404EFC80
{
    Node_1404EFC80* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    int nRefs;                              // 0x10
};

inline unsigned long long Hash_1404EFC80(unsigned long long x)
{
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

inline Node_1404EFC80** FindLink_1404EFC80(Node_1404EFC80** link, unsigned long long key)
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

struct Map_1404EFC80
{
    unsigned long long nBucketCount;        // 0x00
    Node_1404EFC80** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10

    Node_1404EFC80** Bucket(unsigned long long key) { return &ppBuckets[Hash_1404EFC80(key) & (nBucketCount - 1)]; }
    Node_1404EFC80* Find(unsigned long long key)
    {
        if (!ppBuckets)
            return nullptr;
        return *FindLink_1404EFC80(Bucket(key), key);
    }
};

struct Owner_1404EFC80
{
    char pad0x00[0x0C];
    int nState;                             // 0x0C
    void* p10;                              // 0x10
    char pad0x18[0x38 - 0x18];
    Map_1404EFC80 tRefs;                    // 0x38
    char pad0x50[0x2E8 - 0x50];
    bool bLocked;                           // 0x2E8

    void sub_00000001404EFC80(unsigned long long nKey);
};

// In state 3 while locked, restarts the object (through its base 8 bytes below) when the key is held twice.
// 0x00000001404EFC80
void Owner_1404EFC80::sub_00000001404EFC80(unsigned long long nKey)
{
    if (nState != 3 || !p10 || !bLocked)
        return;
    Node_1404EFC80* pNode = tRefs.Find(nKey);
    if (pNode && pNode->nRefs == 2)
        sub_00000001404EE360((sub_00000001404EFC40_Base*)((char*)this - 8));
}
