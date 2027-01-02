// iblis: std:c++17
__declspec(noalias) unsigned long long sub_000000014107F7D0(unsigned long long pHash, unsigned long long pKey);   // 0x000000014107F7D0
// iblis: differs the original was built knowing that this hash writes nothing but its own locals; noalias says the same, and only when the key isn't a pointer
struct Node_140C2E2D0;
__declspec(noalias) Node_140C2E2D0** sub_0000000141087EA0(unsigned long long nIndex, unsigned long long pBucket, unsigned long long pKey);   // 0x0000000141087EA0
// iblis: differs the original was built knowing that this search only reads the map and the key; noalias says the same, and only when the addresses aren't pointers

struct Node
{
    Node* pNext;                            // 0x00
};

struct Key_141087760
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_141087760
{
    Node* pNode;                            // 0x00
    Node** ppBucket;                        // 0x08
    Node** ppEnd;                           // 0x10

    __forceinline Iterator_141087760(Node* p, Node** pp, Node** ppLast) : pNode(p), ppBucket(pp), ppEnd(ppLast) {}
};

// A string-keyed hash map.
struct Map_141087760
{
    unsigned long long nBuckets;            // 0x00
    Node** ppBuckets;                       // 0x08

    __forceinline Iterator_141087760 End() const { return Iterator_141087760(nullptr, ppBuckets + nBuckets, ppBuckets + nBuckets); }
    Iterator_141087760 Find(const Key_141087760& tKey) const;
};

// The entry under tKey, or the end.
// 0x0000000141087760
Iterator_141087760 Map_141087760::Find(const Key_141087760& tKey) const
{
    const unsigned long long nCount = nBuckets;
    if (!ppBuckets)
        return End();
    unsigned long long nHash = sub_000000014107F7D0((unsigned long long)this, (unsigned long long)&tKey);
    nHash &= nBuckets - 1;
    const unsigned long long& nIndex = nHash;
    Node** const ppFound = &ppBuckets[nIndex];
    // The search never reads its first argument, and the original doesn't set it: its value there isn't known.
    Node* const pNode = *(Node**)sub_0000000141087EA0(0, (unsigned long long)ppFound, (unsigned long long)&tKey);
    Node** ppBucket = ppFound;
    if (!pNode)
        ppBucket = ppBuckets + nBuckets;
    return Iterator_141087760(pNode, ppBucket, ppBuckets + nCount);
}
