// 0x0000000141455110: bucket search of the chained hash set keyed by a message (see 0x141454D20, 0x1414551E0):
// walks the bucket's chain and returns the link that points at the node with an equal key (or the last link).
#include <string.h>

struct Descriptor_141455110;

struct Key_141454D20
{
    const char* pName;                  // 0x00
    unsigned long long nNameLength;     // 0x08
    char aPad10[0x18];                  // 0x10
    Descriptor_141455110** ppType;      // 0x28
    char aPad30[0x08];                  // 0x30
    int nKind;                          // 0x38
};

struct Node_141454D20
{
    Node_141454D20* pNext;              // 0x00
    Key_141454D20 tKey;                 // 0x08
};

unsigned long long sub_000000014146CDB0(const Key_141454D20* pKey);   // 0x000000014146CDB0
// The library's equal(first1, last1, first2, last2, predicate, category1, category2) over two ordered maps: the last three
// are empty classes the callee never reads (it takes them at [rsp+0x20..0x30]); link-time code generation dropped their set-up.
bool sub_000000014146D5C0(Descriptor_141455110* pLeft, Descriptor_141455110** ppLeft, Descriptor_141455110* pRight, Descriptor_141455110** ppRight, char tPredicate, char tCategoryLeft, char tCategoryRight);   // 0x000000014146D5C0

static inline int CompareNames_141455110(const char* pLeft, const unsigned long long& nLeft, const char* pRight, const unsigned long long& nRight)
{
    unsigned long long nCount = nRight < nLeft ? nRight : nLeft;
    if (nCount != 0)
    {
        int nResult = memcmp(pLeft, pRight, nCount);
        if (nResult != 0)
            return nResult;
    }
    return (int)(nLeft - nRight);
}

static inline bool KeysEqual_141455110(const Key_141454D20* pLeft, const Key_141454D20* pRight)
{
    return sub_000000014146CDB0(pLeft) == sub_000000014146CDB0(pRight)
        && pLeft->nKind == pRight->nKind
        && CompareNames_141455110(pLeft->pName, pLeft->nNameLength, pRight->pName, pRight->nNameLength) == 0
        && sub_000000014146D5C0(pLeft->ppType[1], pLeft->ppType, pRight->ppType[1], pRight->ppType, 0, 0, 0);
}

// 0x0000000141455110
Node_141454D20** sub_0000000141455110(unsigned long long nBucket, Node_141454D20** ppBucket, const Key_141454D20* pKey)
{
    Node_141454D20** ppLink = ppBucket;
    for (Node_141454D20* pNode = *ppBucket; pNode; pNode = pNode->pNext)
    {
        if (KeysEqual_141455110(pKey, &pNode->tKey))
            break;
        ppLink = &pNode->pNext;
    }
    return ppLink;
}
