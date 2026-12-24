// Looks a name up in the hash table, ignoring ASCII case: each byte, folded to upper case, is mixed into the hash
// with the 64-bit MurmurHash3 finalizer. Returns the iterator {node, bucket end, bucket end}; a table with no
// buckets yet returns the end iterator.
struct sub_00000001404CB310_Node
{
    sub_00000001404CB310_Node* pNext;   // 0x00
    void* pKey;                         // 0x08
};
sub_00000001404CB310_Node* sub_00000001404CB310(void* pThis, sub_00000001404CB310_Node* pHead, void** ppKey);   // 0x00000001404CB310

struct Name_000000014146A650
{
    const char* pText;                  // 0x00
    unsigned long long nLength;         // 0x08
};

struct Iterator_000000014146A650
{
    sub_00000001404CB310_Node* pNode;   // 0x00
    sub_00000001404CB310_Node* pBucket; // 0x08  the bucket end when not found
    sub_00000001404CB310_Node* pEnd;    // 0x10
};

struct Table_000000014146A650
{
    unsigned long long nBuckets;            // 0x00  a power of two
    sub_00000001404CB310_Node* pBuckets;    // 0x08

    Iterator_000000014146A650 sub_000000014146A650(const Name_000000014146A650* pName);
};

static __forceinline unsigned long long Mix_000000014146A650(unsigned long long nHash)
{
    nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
    nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return nHash ^ (nHash >> 33);
}

// 0x000000014146A650
Iterator_000000014146A650 Table_000000014146A650::sub_000000014146A650(const Name_000000014146A650* pName)
{
    Iterator_000000014146A650 tResult;
    if (!pBuckets)
    {
        tResult.pNode = nullptr;
        tResult.pBucket = pBuckets + nBuckets;
        tResult.pEnd = pBuckets + nBuckets;
        return tResult;
    }
    unsigned long long nHash = 0;
    for (const char* p = pName->pText, *pEnd = p + pName->nLength; p != pEnd; ++p)
    {
        int c = *p;
        if ((unsigned char)(c - 'a') <= 'z' - 'a')
            c -= 0x20;
        nHash = Mix_000000014146A650((unsigned int)c ^ nHash);
    }
    sub_00000001404CB310_Node* pBucket = &pBuckets[(nBuckets - 1) & nHash];
    sub_00000001404CB310_Node* pPrev = sub_00000001404CB310(this, pBucket, (void**)pName);
    sub_00000001404CB310_Node* pNode = pPrev->pNext;
    if (!pNode)
        pBucket = pBuckets + nBuckets;
    tResult.pNode = pNode;
    tResult.pBucket = pBucket;
    tResult.pEnd = pBuckets + nBuckets;
    return tResult;
}
