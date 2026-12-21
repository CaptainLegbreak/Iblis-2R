extern "C" int __cdecl memcmp(const void* p1, const void* p2, unsigned long long n);
extern "C" unsigned long long __cdecl strlen(const char* psz);
#pragma intrinsic(strlen)

struct Node_140D46520
{
    Node_140D46520* pRoot;                  // 0x00 (the anchor's root; a node's parent)
    Node_140D46520* pLeft;                  // 0x08
    Node_140D46520* pRight;                 // 0x10
    char pad18[0x08];
    const char* pKey;                       // 0x20
    unsigned long long nKeyLength;          // 0x28
    char pad30[0x20];
    unsigned char nLevel;                   // 0x50
};

// The registry's anchor node (its root at 0, the end of the tree is the anchor itself).
extern Node_140D46520 g_0000000141D23BF8;   // 0x0000000141D23BF8

inline int CompareKeys_140D46520(const char* pA, unsigned long long nA, const char* pB, unsigned long long nB)
{
    unsigned long long n = (nB >= nA) ? nA : nB;
    int nResult = n ? memcmp(pA, pB, n) : 0;
    if (nResult != 0)
        return nResult;
    return (int)(nA - nB);
}

// Whether the named entry exists in the registry with a level from 1 to nMaxLevel.
// 0x0000000140D46520
bool sub_0000000140D46520(const char* pszName, unsigned char nMaxLevel)
{
    unsigned long long nLength = *pszName ? strlen(pszName) : 0;

    Node_140D46520* pEnd = &g_0000000141D23BF8;
    Node_140D46520* pBest = pEnd;
    for (Node_140D46520* pNode = pEnd->pRoot; pNode; )
    {
        if (CompareKeys_140D46520(pNode->pKey, pNode->nKeyLength, pszName, nLength) >= 0)
        {
            pBest = pNode;
            pNode = pNode->pLeft;
        }
        else
            pNode = pNode->pRight;
    }
    if (pBest == pEnd || CompareKeys_140D46520(pszName, nLength, pBest->pKey, pBest->nKeyLength) < 0)
        return false;
    unsigned char nLevel = pBest->nLevel;
    return nLevel >= 1 && nLevel <= nMaxLevel;
}
