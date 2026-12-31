typedef unsigned long long uint64_t;
#pragma intrinsic(memcmp)
__declspec(noalias) uint64_t sub_000000014005F960(uint64_t pKey, uint64_t len);   // 0x000000014005F960
// iblis: differs the original was built knowing that this hash writes nothing but its own locals; noalias says the same, and only when the key isn't a pointer
__forceinline unsigned long long HashText(const void* p, unsigned long long n) { return sub_000000014005F960((unsigned long long)p, n); }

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
__declspec(noalias) Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, unsigned long long pBucket, unsigned long long pKey);   // 0x0000000140064A60
// iblis: differs the original was built knowing that this search only reads the map and the key; noalias says the same, and only when the addresses aren't pointers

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

    __forceinline Iterator_1412E75B0(Node_1412E75B0* p, Node_1412E75B0** pp, Node_1412E75B0** ppLast) : pNode(p), ppBucket(pp), ppEnd(ppLast) {}
};

struct HashMap_1412E75B0
{
    unsigned long long nBuckets;     // 0x00
    Node_1412E75B0** ppBuckets;      // 0x08
    unsigned long long nCount;       // 0x10

    __forceinline Iterator_1412E75B0 End() { return Iterator_1412E75B0(nullptr, ppBuckets + nBuckets, ppBuckets + nBuckets); }
    __forceinline Iterator_1412E75B0 Find(const String_140C2E2D0& tKey)
    {
        if (!ppBuckets)
            return End();
        unsigned long long nHash = HashText(tKey.pData, tKey.nSize);
        nHash &= nBuckets - 1;
        const unsigned long long& nIndex = nHash;
        Node_1412E75B0** const ppFound = &ppBuckets[nIndex];
        // The search never reads its first argument, and the original doesn't set it: its value there isn't known.
        Node_1412E75B0* const pNode = *(Node_1412E75B0**)sub_0000000140064A60(0, (unsigned long long)ppFound, (unsigned long long)&tKey);
        Node_1412E75B0** ppBucket = ppFound;
        if (!pNode)
            ppBucket = ppBuckets + nBuckets;
        return Iterator_1412E75B0(pNode, ppBucket, ppBuckets + nBuckets);
    }

    Iterator_1412E75B0 Erase(Iterator_1412E75B0 tWhere);   // 0x00000001412E75B0
};

struct Owner_1412E83E0
{
    char unk00[0x1A8];
    HashMap_1412E75B0 tEntries;             // 0x1A8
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
    const Iterator_1412E75B0 it = pOwner->tEntries.Find(tName);
    if (it.pNode)
    {
        Entry_1412E83E0* const pEntry = it.pNode->pEntry;
        if (pEntry && pEntry->pListener)
            pEntry->pListener->Detach();
        pOwner->tEntries.Erase(it);
    }
}
