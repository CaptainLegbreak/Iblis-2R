struct Node_140CC3890
{
    Node_140CC3890* pNext;                  // 0x00
    int nKey;                               // 0x08
};

// A hash set keyed by int, followed by the key this entry looks itself up by.
struct Entry_140CC3890
{
    unsigned long long nBuckets;            // 0x00, a power of two
    Node_140CC3890** ppBuckets;             // 0x08
    char unk0x10[0x58];
    int nKey;                               // 0x68
    char unk0x6C[0x15C];
};

// The 64-bit finalizer of MurmurHash3.
inline unsigned long long Mix_140CC3890(unsigned long long n)
{
    n = (n ^ (n >> 33)) * 0xFF51AFD7ED558CCDull;
    n = (n ^ (n >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return n ^ (n >> 33);
}

inline Node_140CC3890* Find_140CC3890(Entry_140CC3890* pEntry, long long nKey)
{
    Node_140CC3890** ppBuckets = pEntry->ppBuckets;
    if (!ppBuckets)
        return 0;
    Node_140CC3890** ppNode = &ppBuckets[Mix_140CC3890(nKey) & (pEntry->nBuckets - 1)];
    for (Node_140CC3890* pNode = *ppNode; pNode && (int)nKey != pNode->nKey; pNode = *ppNode)
        ppNode = &pNode->pNext;
    return *ppNode;
}

// Says whether entry nIndex's set holds the entry's own key.
// 0x0000000140CC3890
bool sub_0000000140CC3890(Entry_140CC3890* pEntries, unsigned int nIndex)
{
    return Find_140CC3890(&pEntries[nIndex], pEntries[nIndex].nKey) != 0;
}
