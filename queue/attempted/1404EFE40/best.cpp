struct State_1404EE360;
void sub_00000001404EE360(State_1404EE360* pBase);   // 0x00000001404EE360

struct Node_1404EFE40
{
    Node_1404EFE40* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    int nRefs;                              // 0x10
};

inline unsigned long long Hash_1404EFE40(unsigned long long x)
{
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

inline Node_1404EFE40** FindLink_1404EFE40(Node_1404EFE40** link, unsigned long long key)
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

struct Node_140518110;
struct Iterator_140518110
{
    Node_140518110* pNode;                  // 0x00
    Node_140518110** ppBucket;              // 0x08
    Node_140518110** ppEnd;                 // 0x10

    Iterator_140518110() {}
    Iterator_140518110(Node_140518110* p, Node_140518110** pp, Node_140518110** ppE) : pNode(p), ppBucket(pp), ppEnd(ppE) {}
    bool operator!=(const Iterator_140518110& t) const { return pNode != t.pNode; }
    bool operator==(const Iterator_140518110& t) const { return pNode == t.pNode; }
};
struct Map_140518110
{
    unsigned long long nBuckets;            // 0x00
    Node_140518110** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10

    Iterator_140518110 Erase(Iterator_140518110 tWhere);   // 0x0000000140518110

    Iterator_140518110 End()
    {
        return Iterator_140518110(nullptr, ppBuckets + nBuckets, ppBuckets + nBuckets);
    }
    Iterator_140518110 Find(unsigned long long key)
    {
        struct View { unsigned long long nCount; Node_140518110** pp; } v = { nBuckets, ppBuckets };
        if (!v.pp)
            return Iterator_140518110(nullptr, v.pp + v.nCount, v.pp + v.nCount);
        Node_1404EFE40** ppBucket = reinterpret_cast<Node_1404EFE40**>(v.pp) + (Hash_1404EFE40(key) & (v.nCount - 1));
        Node_1404EFE40* pNode = *FindLink_1404EFE40(ppBucket, key);
        if (!pNode)
            return Iterator_140518110(nullptr, v.pp + v.nCount, v.pp + v.nCount);
        return Iterator_140518110(reinterpret_cast<Node_140518110*>(pNode), reinterpret_cast<Node_140518110**>(ppBucket), v.pp + v.nCount);
    }
};

struct Base_1404EFE40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
};

struct Owner_1404EFE40
{
    char pad0x00[0x0C];
    int nState;                             // 0x0C
    char pad0x10[0x28];
    Map_140518110 tRefs;                    // 0x38
    char pad0x50[0x2E8 - 0x50];
    bool bLocked;                           // 0x2E8

    void sub_00000001404EFE40(unsigned long long nKey);
};

// In state 3, for a held key: tells the base when not locked, restarts it when the key is held twice, and drops the
// entry otherwise.
// 0x00000001404EFE40
void Owner_1404EFE40::sub_00000001404EFE40(unsigned long long nKey)
{
    if (nState != 3)
        return;
    Iterator_140518110 tWhere = tRefs.Find(nKey);
    if (!tWhere.pNode)
        return;
    if (!bLocked)
        reinterpret_cast<Base_1404EFE40*>((char*)this - 8)->Slot2();
    else if (reinterpret_cast<Node_1404EFE40*>(tWhere.pNode)->nRefs == 2)
        sub_00000001404EE360((State_1404EE360*)((char*)this - 8));
    else
        tWhere = tRefs.Erase(tWhere);
}
