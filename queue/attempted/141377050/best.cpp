typedef unsigned long long uint64_t;
uint64_t sub_0000000140064860(const char* key, uint64_t len);   // 0x0000000140064860

struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Node_140CA9E50
{
    Node_140CA9E50* pNext;                  // 0x00
    String_140CA9E50 tKey;                  // 0x08
};
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

struct Listener_141377050
{
    virtual void Slot0();
    virtual void Detach();                  // 0x08
};

struct Entry_141377050
{
    char unk00[0x48];
    Listener_141377050* pListener;          // 0x48
};

// A map node: the next link, the key, then the entry it maps to.
struct Node_141376220
{
    Node_141376220* pNext;                  // 0x00
    String_140CA9E50 tKey;                  // 0x08
    char unk18[0x18];
    Entry_141377050* pEntry;                // 0x30
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_141376220
{
    Node_141376220* pNode;
    Node_141376220** ppBucket;
    Node_141376220** ppEnd;
};

struct HashMap_141376220
{
    unsigned long long nBuckets;     // 0x00
    Node_141376220** ppBuckets;      // 0x08
    unsigned long long nCount;       // 0x10

    Iterator_141376220 Erase(Iterator_141376220 tWhere);   // 0x0000000141376220
};

struct Owner_141377050
{
    char unk00[0x1A0];
    HashMap_141376220 tEntries;             // 0x1A0
};

struct Handle_141377050
{
    char unk00[8];
    Owner_141377050* pOwner;                // 0x08
    String_140CA9E50 tName;                 // 0x10

    void Remove();
};

// Takes this handle's name out of its owner's map, first letting the mapped entry's listener detach.
// 0x0000000141377050
void Handle_141377050::Remove()
{
    HashMap_141376220& tMap = pOwner->tEntries;
    Node_141376220** ppBuckets = tMap.ppBuckets;
    if (!ppBuckets)
        return;
    unsigned long long nBuckets = tMap.nBuckets;
    unsigned long long nHash = sub_0000000140064860(tName.pData, tName.nSize);
    Node_141376220** ppBucket = &ppBuckets[(nBuckets - 1) & nHash];
    Node_141376220* pNode = *(Node_141376220**)sub_0000000140069FB0(nHash, (Node_140CA9E50**)ppBucket, &tName);
    Iterator_141376220 tWhere;
    tWhere.pNode = pNode;
    tWhere.ppBucket = pNode ? ppBucket : ppBuckets + nBuckets;
    tWhere.ppEnd = ppBuckets + nBuckets;
    if (!tWhere.pNode)
        return;
    Entry_141377050* pEntry = tWhere.pNode->pEntry;
    if (pEntry && pEntry->pListener)
        pEntry->pListener->Detach();
    tWhere = pOwner->tEntries.Erase(tWhere);
}
