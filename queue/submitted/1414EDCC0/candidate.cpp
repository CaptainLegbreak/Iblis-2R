// 0x00000001414EDCC0  copy constructor of a named tree: copies the name, then the tree (cleared, its nodes copied
// with 0x00000001414EDDA0, then its leftmost and rightmost nodes found and its count copied).

#include <new>

using U64 = unsigned long long;

struct String_140035890
{
    char* pData;                            // 0x00
    U64 nSize;                              // 0x08
    U64 nCapacity;                          // 0x10
    char aBuffer[16];                       // 0x18
    String_140035890(const String_140035890& tSource);
};

void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

inline String_140035890::String_140035890(const String_140035890& tSource)
{
    sub_000000014005CDA0(this, tSource.pData, tSource.nSize);
}

struct Node_1414EDDA0;
struct Node_1414DFB80;

struct TreeOwner_1414EDDA0
{
    Node_1414EDDA0* pRoot;                  // 0x00
    Node_1414EDDA0* pLeftmost;              // 0x08
    Node_1414EDDA0* pRightmost;             // 0x10
    unsigned char nColor;                   // 0x18
    U64 nCount;                             // 0x20

    TreeOwner_1414EDDA0(const TreeOwner_1414EDDA0& tOther);
};

struct Node_1414EDDA0
{
    Node_1414EDDA0* pParent;                // 0x00
    Node_1414EDDA0* pLeft;                  // 0x08
    Node_1414EDDA0* pRight;                 // 0x10
};

void sub_00000001414DFB80(void* pTree, Node_1414DFB80* pNode);   // 0x00000001414DFB80
Node_1414EDDA0* sub_00000001414EDDA0(TreeOwner_1414EDDA0* pTree, const Node_1414EDDA0* pSource, Node_1414EDDA0* pParent);   // 0x00000001414EDDA0

inline TreeOwner_1414EDDA0::TreeOwner_1414EDDA0(const TreeOwner_1414EDDA0& tOther)
{
    pRoot = nullptr;
    pLeftmost = (Node_1414EDDA0*)this;
    pRightmost = (Node_1414EDDA0*)this;
    nColor = 0;
    nCount = 0;
    if (this == &tOther)
        return;
    sub_00000001414DFB80(this, (Node_1414DFB80*)pRoot);
    pRoot = nullptr;
    pLeftmost = (Node_1414EDDA0*)this;
    pRightmost = (Node_1414EDDA0*)this;
    nCount = 0;
    if (!tOther.pRoot)
        return;
    pRoot = sub_00000001414EDDA0(this, tOther.pRoot, (Node_1414EDDA0*)this);
    Node_1414EDDA0* pNode = pRoot;
    while (pNode->pLeft)
        pNode = pNode->pLeft;
    pLeftmost = pNode;
    pNode = pRoot;
    while (pNode->pRight)
        pNode = pNode->pRight;
    pRightmost = pNode;
    nCount = tOther.nCount;
}

struct Record_1414EDCC0
{
    String_140035890 tName;                 // 0x00
    TreeOwner_1414EDDA0 tTree;              // 0x28
};

// 0x00000001414EDCC0
Record_1414EDCC0* sub_00000001414EDCC0(Record_1414EDCC0* pThis, const Record_1414EDCC0* pOther)
{
    new (&pThis->tName) String_140035890(pOther->tName);
    new (&pThis->tTree) TreeOwner_1414EDDA0(pOther->tTree);
    return pThis;
}
