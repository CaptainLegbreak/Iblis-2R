struct Allocator_1400A1690;
struct AllocatorTable_1400A1690
{
    void* pfnSlot0;
    void* (*pfnAlloc)(Allocator_1400A1690* pThis, unsigned long long nSize, unsigned long long nAlign);   // 0x08
};
struct Allocator_1400A1690
{
    const AllocatorTable_1400A1690* pTable;
};
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RBNode_1400A60F0;
void sub_00000001400A60F0(RBNode_1400A60F0** ppRoot, RBNode_1400A60F0* pNode);   // 0x00000001400A60F0

#pragma pack(push, 4)
struct Key_1400A1690
{
    bool bSet;                              // 0x00
    bool bOther;                            // 0x01
    unsigned short nKind;                   // 0x02
    unsigned long long nId;                 // 0x04
};
#pragma pack(pop)

struct Node_1400A1690
{
    Node_1400A1690* pParent;                // 0x00
    Node_1400A1690* pLeft;                  // 0x08
    Node_1400A1690* pRight;                 // 0x10
    bool bBlack;                            // 0x18
    int nUnknown1C;                         // 0x1C
    Key_1400A1690 tKey;                     // 0x20
};

struct Set_1400A1690
{
    Node_1400A1690* pRoot;                  // 0x00
    Node_1400A1690* pLeftmost;              // 0x08
    Node_1400A1690* pRightmost;             // 0x10
    unsigned long long nUnknown18;          // 0x18
    unsigned long long nCount;              // 0x20
};

struct Place_1400A5D20
{
    Node_1400A1690* pParent;                // 0x00
    Node_1400A1690** ppLink;                // 0x08, null when the key is there already
};
// noalias: the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) Place_1400A5D20* sub_00000001400A5D20(Set_1400A1690* pSet, Place_1400A5D20* pPlace, const Key_1400A1690* pKey);   // 0x00000001400A5D20

inline void Insert_1400A1690(Set_1400A1690* pSet, const Key_1400A1690& tKey)
{
    Place_1400A5D20 tPlace;
    sub_00000001400A5D20(pSet, &tPlace, &tKey);
    Node_1400A1690** ppLink = tPlace.ppLink;
    if (!ppLink)
        return;
    Allocator_1400A1690* pAllocator = (Allocator_1400A1690*)sub_0000000140B3AC60();
    auto pfnAlloc = pAllocator->pTable->pfnAlloc;
    Node_1400A1690* pNode = (Node_1400A1690*)pfnAlloc(pAllocator, sizeof(Node_1400A1690), 0x10);
    Key_1400A1690 tCopy = tKey;
    pNode->tKey = tCopy;
    ++pSet->nCount;
    Node_1400A1690* pParent = tPlace.pParent;
    pNode->pParent = pParent;
    pNode->pLeft = nullptr;
    pNode->pRight = nullptr;
    pNode->bBlack = false;
    if (pParent == (Node_1400A1690*)pSet)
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
    sub_00000001400A60F0((RBNode_1400A60F0**)pSet, (RBNode_1400A60F0*)pNode);
}

// Adds the key made of the kind, the id and the flag to the set.
// 0x00000001400A1690
void sub_00000001400A1690(unsigned short nKind, unsigned long long nId, Set_1400A1690* pSet, int nFlag)
{
    Key_1400A1690 tKey;
    tKey.nKind = nKind;
    tKey.nId = nId;
    tKey.bOther = false;
    tKey.bSet = nFlag != 0;
    Insert_1400A1690(pSet, tKey);
}
