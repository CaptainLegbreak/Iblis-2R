// 0x000000014145F690  copy constructor of a named tree: copies the name, then the tree (cleared, its nodes copied
// with 0x000000014145F770, then its leftmost and rightmost nodes found and its count copied).

#include <new>

using U64 = unsigned long long;

struct String_1400357E0
{
    char* pData;                            // 0x00
    U64 nSize;                              // 0x08
    U64 nCapacity;                          // 0x10
    char aBuffer[16];                       // 0x18
    String_1400357E0(const String_1400357E0& tSource);
};

void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

inline String_1400357E0::String_1400357E0(const String_1400357E0& tSource)
{
    sub_000000014005CDB0(this, tSource.pData, tSource.nSize);
}

struct Node_14145F770;
struct Node_141451550;

struct TreeOwner_14145F770
{
    Node_14145F770* pRoot;                  // 0x00
    Node_14145F770* pLeftmost;              // 0x08
    Node_14145F770* pRightmost;             // 0x10
    unsigned char nColor;                   // 0x18
    U64 nCount;                             // 0x20

    TreeOwner_14145F770(const TreeOwner_14145F770& tOther);
};

struct Node_14145F770
{
    Node_14145F770* pParent;                // 0x00
    Node_14145F770* pLeft;                  // 0x08
    Node_14145F770* pRight;                 // 0x10
};

void sub_0000000141451550(void* pTree, Node_141451550* pNode);   // 0x0000000141451550
Node_14145F770* sub_000000014145F770(TreeOwner_14145F770* pTree, const Node_14145F770* pSource, Node_14145F770* pParent);   // 0x000000014145F770

inline TreeOwner_14145F770::TreeOwner_14145F770(const TreeOwner_14145F770& tOther)
{
    pRoot = nullptr;
    pLeftmost = (Node_14145F770*)this;
    pRightmost = (Node_14145F770*)this;
    nColor = 0;
    nCount = 0;
    if (this == &tOther)
        return;
    sub_0000000141451550(this, (Node_141451550*)pRoot);
    pRoot = nullptr;
    pLeftmost = (Node_14145F770*)this;
    pRightmost = (Node_14145F770*)this;
    nCount = 0;
    if (!tOther.pRoot)
        return;
    pRoot = sub_000000014145F770(this, tOther.pRoot, (Node_14145F770*)this);
    Node_14145F770* pNode = pRoot;
    while (pNode->pLeft)
        pNode = pNode->pLeft;
    pLeftmost = pNode;
    pNode = pRoot;
    while (pNode->pRight)
        pNode = pNode->pRight;
    pRightmost = pNode;
    nCount = tOther.nCount;
}

struct Record_14145F690
{
    String_1400357E0 tName;                 // 0x00
    TreeOwner_14145F770 tTree;              // 0x28
};

// 0x000000014145F690
Record_14145F690* sub_000000014145F690(Record_14145F690* pThis, const Record_14145F690* pOther)
{
    new (&pThis->tName) String_1400357E0(pOther->tName);
    new (&pThis->tTree) TreeOwner_14145F770(pOther->tTree);
    return pThis;
}
