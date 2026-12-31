// iblis: std:c++17
__declspec(noalias) unsigned long long sub_000000014005F960(unsigned long long pKey, unsigned long long nKeyLength);   // 0x000000014005F960
// iblis: differs the original was built knowing that this hash writes nothing but its own locals; noalias says the same, and only when the key isn't a pointer
__forceinline unsigned long long HashText(const void* p, unsigned long long n) { return sub_000000014005F960((unsigned long long)p, n); }
struct Node_140C2E2D0;
__declspec(noalias) Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, unsigned long long pBucket, unsigned long long pKey);   // 0x0000000140064A60
// iblis: differs the original was built knowing that this search only reads the map and the key; noalias says the same, and only when the addresses aren't pointers

struct Node
{
    Node* pNext;                            // 0x00
};

struct Key_1400845E0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_1400845E0
{
    Node* pNode;                            // 0x00
    Node** ppBucket;                        // 0x08
    Node** ppEnd;                           // 0x10

    __forceinline Iterator_1400845E0(Node* p, Node** pp, Node** ppLast) : pNode(p), ppBucket(pp), ppEnd(ppLast) {}
};

// A string-keyed hash map.
struct Map_1400845E0
{
    unsigned long long nBuckets;            // 0x00
    Node** ppBuckets;                       // 0x08

    __forceinline Iterator_1400845E0 End() const { return Iterator_1400845E0(nullptr, ppBuckets + nBuckets, ppBuckets + nBuckets); }
    Iterator_1400845E0 Find(const Key_1400845E0& tKey) const;
};

// The entry under tKey, or the end.
// 0x00000001400845E0
Iterator_1400845E0 Map_1400845E0::Find(const Key_1400845E0& tKey) const
{
    const unsigned long long nCount = nBuckets;
    if (!ppBuckets)
        return End();
    unsigned long long nHash = HashText(tKey.pData, tKey.nSize);
    nHash &= nBuckets - 1;
    const unsigned long long& nIndex = nHash;
    Node** const ppFound = &ppBuckets[nIndex];
    // The search never reads its first argument, and the original doesn't set it: its value there isn't known.
    Node* const pNode = *(Node**)sub_0000000140064A60(0, (unsigned long long)ppFound, (unsigned long long)&tKey);
    Node** ppBucket = ppFound;
    if (!pNode)
        ppBucket = ppBuckets + nBuckets;
    return Iterator_1400845E0(pNode, ppBucket, ppBuckets + nCount);
}
