// 0x00000001414E3740: bucket search of the chained hash set keyed by a message (see 0x1414E3350, 0x1414E3810):
// walks the bucket's chain and returns the link that points at the node with an equal key (or the last link).
#include <string.h>

struct Descriptor_1414E3740;

struct Key_1414E3350
{
    const char* pName;                  // 0x00
    unsigned long long nNameLength;     // 0x08
    char aPad10[0x18];                  // 0x10
    Descriptor_1414E3740** ppType;      // 0x28
    char aPad30[0x08];                  // 0x30
    int nKind;                          // 0x38
};

struct Node_1414E3350
{
    Node_1414E3350* pNext;              // 0x00
    Key_1414E3350 tKey;                 // 0x08
};

unsigned long long sub_00000001414FB3E0(const Key_1414E3350* pKey);   // 0x00000001414FB3E0
// The library's equal(first1, last1, first2, last2, predicate, category1, category2) over two ordered maps: the last three
// are empty classes the callee never reads (it takes them at [rsp+0x20..0x30]); link-time code generation dropped their set-up.
bool sub_00000001414FBBF0(Descriptor_1414E3740* pLeft, Descriptor_1414E3740** ppLeft, Descriptor_1414E3740* pRight, Descriptor_1414E3740** ppRight, char tPredicate, char tCategoryLeft, char tCategoryRight);   // 0x00000001414FBBF0

static inline int CompareNames_1414E3740(const char* pLeft, const unsigned long long& nLeft, const char* pRight, const unsigned long long& nRight)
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

static inline bool KeysEqual_1414E3740(const Key_1414E3350* pLeft, const Key_1414E3350* pRight)
{
    return sub_00000001414FB3E0(pLeft) == sub_00000001414FB3E0(pRight)
        && pLeft->nKind == pRight->nKind
        && CompareNames_1414E3740(pLeft->pName, pLeft->nNameLength, pRight->pName, pRight->nNameLength) == 0
        && sub_00000001414FBBF0(pLeft->ppType[1], pLeft->ppType, pRight->ppType[1], pRight->ppType, 0, 0, 0);
}

// 0x00000001414E3740
Node_1414E3350** sub_00000001414E3740(unsigned long long nBucket, Node_1414E3350** ppBucket, const Key_1414E3350* pKey)
{
    Node_1414E3350** ppLink = ppBucket;
    for (Node_1414E3350* pNode = *ppBucket; pNode; pNode = pNode->pNext)
    {
        if (KeysEqual_1414E3740(pKey, &pNode->tKey))
            break;
        ppLink = &pNode->pNext;
    }
    return ppLink;
}
