struct Allocator_1400B4B80;
struct AllocatorTable_1400B4B80
{
    void* pfnSlot0;
    void* (*pfnAlloc)(Allocator_1400B4B80* pThis, unsigned long long nSize, unsigned long long nAlign);   // 0x08
};
struct Allocator_1400B4B80
{
    const AllocatorTable_1400B4B80* pTable;
};
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RBNode_1400BD060;
void sub_00000001400BD060(RBNode_1400BD060** ppRoot, RBNode_1400BD060* pNode);   // 0x00000001400BD060

#pragma pack(push, 4)
struct Key_1400B4B80
{
    bool bSet;                              // 0x00
    bool bOther;                            // 0x01
    unsigned short nKind;                   // 0x02
    unsigned long long nId;                 // 0x04
};
#pragma pack(pop)

struct Node_1400B4B80
{
    Node_1400B4B80* pParent;                // 0x00
    Node_1400B4B80* pLeft;                  // 0x08
    Node_1400B4B80* pRight;                 // 0x10
    bool bBlack;                            // 0x18
    int nUnknown1C;                         // 0x1C
    Key_1400B4B80 tKey;                     // 0x20
};

struct Set_1400B4B80
{
    Node_1400B4B80* pRoot;                  // 0x00
    Node_1400B4B80* pLeftmost;              // 0x08
    Node_1400B4B80* pRightmost;             // 0x10
    unsigned long long nUnknown18;          // 0x18
    unsigned long long nCount;              // 0x20
};

struct Place_1400BCC90
{
    Node_1400B4B80* pParent;                // 0x00
    Node_1400B4B80** ppLink;                // 0x08, null when the key is there already
};
// noalias: the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) Place_1400BCC90* sub_00000001400BCC90(Set_1400B4B80* pSet, Place_1400BCC90* pPlace, const Key_1400B4B80* pKey);   // 0x00000001400BCC90

inline void Insert_1400B4B80(Set_1400B4B80* pSet, const Key_1400B4B80& tKey)
{
    Place_1400BCC90 tPlace;
    sub_00000001400BCC90(pSet, &tPlace, &tKey);
    Node_1400B4B80** ppLink = tPlace.ppLink;
    if (!ppLink)
        return;
    Allocator_1400B4B80* pAllocator = (Allocator_1400B4B80*)sub_0000000140BB4BD0();
    auto pfnAlloc = pAllocator->pTable->pfnAlloc;
    Node_1400B4B80* pNode = (Node_1400B4B80*)pfnAlloc(pAllocator, sizeof(Node_1400B4B80), 0x10);
    Key_1400B4B80 tCopy = tKey;
    pNode->tKey = tCopy;
    ++pSet->nCount;
    Node_1400B4B80* pParent = tPlace.pParent;
    pNode->pParent = pParent;
    pNode->pLeft = nullptr;
    pNode->pRight = nullptr;
    pNode->bBlack = false;
    if (pParent == (Node_1400B4B80*)pSet)
    {
        pSet->pRoot = pNode;
        pSet->pLeftmost = pNode;
        pSet->pRightmost = pNode;
    }
    else
    {
        *ppLink = pNode;
        if (pParent == pSet->pLeftmost && ppLink == &pParent->pLeft)
            pSet->pLeftmost = pNode;
        if (pParent == pSet->pRightmost && ppLink == &pParent->pRight)
            pSet->pRightmost = pNode;
    }
    sub_00000001400BD060((RBNode_1400BD060**)pSet, (RBNode_1400BD060*)pNode);
}

// Adds the key made of the kind, the id and the flag to the set.
// 0x00000001400B4B80
void sub_00000001400B4B80(unsigned short nKind, unsigned long long nId, Set_1400B4B80* pSet, int nFlag)
{
    Key_1400B4B80 tKey;
    tKey.nKind = nKind;
    tKey.nId = nId;
    tKey.bOther = false;
    tKey.bSet = nFlag != 0;
    Insert_1400B4B80(pSet, tKey);
}
