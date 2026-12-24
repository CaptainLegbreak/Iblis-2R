typedef unsigned long long uint64_t;
uint64_t sub_000000014005F960(const char* key, uint64_t len);   // 0x000000014005F960

struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Node_140C2E2D0
{
    Node_140C2E2D0* pNext;                  // 0x00
    String_140C2E2D0 tKey;                  // 0x08
};
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

struct Listener_1412E83E0
{
    virtual void Slot0();
    virtual void Detach();                  // 0x08
};

struct Entry_1412E83E0
{
    char unk00[0x48];
    Listener_1412E83E0* pListener;          // 0x48
};

// A map node: the next link, the key, then the entry it maps to.
struct Node_1412E75B0
{
    Node_1412E75B0* pNext;                  // 0x00
    String_140C2E2D0 tKey;                  // 0x08
    char unk18[0x18];
    Entry_1412E83E0* pEntry;                // 0x30
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_1412E75B0
{
    Node_1412E75B0* pNode;
    Node_1412E75B0** ppBucket;
    Node_1412E75B0** ppEnd;
};

struct HashMap_1412E75B0
{
    unsigned long long nBuckets;     // 0x00
    Node_1412E75B0** ppBuckets;      // 0x08
    unsigned long long nCount;       // 0x10

    Iterator_1412E75B0 Erase(Iterator_1412E75B0 tWhere);   // 0x00000001412E75B0
};

struct Owner_1412E83E0
{
    char unk00[0x1A0];
    HashMap_1412E75B0 tEntries;             // 0x1A0
};

struct Handle_1412E83E0
{
    char unk00[8];
    Owner_1412E83E0* pOwner;                // 0x08
    String_140C2E2D0 tName;                 // 0x10

    void Remove();
};

// Takes this handle's name out of its owner's map, first letting the mapped entry's listener detach.
// 0x00000001412E83E0
void Handle_1412E83E0::Remove()
{
    HashMap_1412E75B0& tMap = pOwner->tEntries;
    Node_1412E75B0** ppBuckets = tMap.ppBuckets;
    if (!ppBuckets)
        return;
    unsigned long long nBuckets = tMap.nBuckets;
    unsigned long long nHash = sub_000000014005F960(tName.pData, tName.nSize);
    Node_1412E75B0** ppBucket = &ppBuckets[(nBuckets - 1) & nHash];
    Node_1412E75B0* pNode = *(Node_1412E75B0**)sub_0000000140064A60(nHash, (Node_140C2E2D0**)ppBucket, &tName);
    Iterator_1412E75B0 tWhere;
    tWhere.pNode = pNode;
    tWhere.ppBucket = pNode ? ppBucket : ppBuckets + nBuckets;
    tWhere.ppEnd = ppBuckets + nBuckets;
    if (!tWhere.pNode)
        return;
    Entry_1412E83E0* pEntry = tWhere.pNode->pEntry;
    if (pEntry && pEntry->pListener)
        pEntry->pListener->Detach();
    tWhere = pOwner->tEntries.Erase(tWhere);
}
