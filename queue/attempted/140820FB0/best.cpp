using U64 = unsigned long long;


struct Allocator;
struct AllocatorTable { void (*slot0)(); void* (*allocate)(Allocator*, U64, U64); };
struct Allocator { const AllocatorTable* table; };
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RBNode_1400BD060;
void sub_00000001400BD060(RBNode_1400BD060** ppRoot, RBNode_1400BD060* pNode);   // 0x00000001400BD060
struct TreeNode_1400B0EC0;
TreeNode_1400B0EC0* sub_00000001400B0EC0(TreeNode_1400B0EC0* pNode);   // 0x00000001400B0EC0


struct SetNode_140820FB0
{
    SetNode_140820FB0* pParent;             // 0x00
    SetNode_140820FB0* pLeft;               // 0x08
    SetNode_140820FB0* pRight;              // 0x10
    bool bBlack;                            // 0x18
    long long nKey;                         // 0x20
};

struct Set_140820FB0
{
    SetNode_140820FB0* pRoot;               // 0x00
    SetNode_140820FB0* pLeftmost;           // 0x08
    SetNode_140820FB0* pRightmost;          // 0x10
    U64 nUnknown18;
    U64 nCount;                             // 0x20

    struct InsertResult_140820FB0 Insert(const long long& nKey);
};

struct InsertResult_140820FB0
{
    SetNode_140820FB0* pNode;
    bool bInserted;
};

// Adds the key to a set of 64-bit integers unless it is already there; returns the key's node and whether it was
// added.
// 0x0000000140820FB0
InsertResult_140820FB0 Set_140820FB0::Insert(const long long& nKey)
{
    Set_140820FB0* pSet = this;
    SetNode_140820FB0* pParent = (SetNode_140820FB0*)pSet;
    SetNode_140820FB0** ppSlot;
    SetNode_140820FB0* pNode = pSet->pRoot;
    if (pNode)
    {
        long long nNodeKey;
        do
        {
            nNodeKey = pNode->nKey;
            pParent = pNode;
            pNode = nKey < nNodeKey ? pNode->pLeft : pNode->pRight;
        } while (pNode);
        if (nKey >= nNodeKey)
        {
            if (nKey <= nNodeKey)
                return { pParent, false };
            ppSlot = &pParent->pRight;
            goto Found;
        }
    }
    if (pParent != pSet->pLeftmost)
    {
        SetNode_140820FB0* pPrev = (SetNode_140820FB0*)sub_00000001400B0EC0((TreeNode_1400B0EC0*)pParent);
        if (pPrev->nKey >= nKey)
            return { pPrev, false };
    }
    ppSlot = &pParent->pLeft;
Found:
    if (!ppSlot)
        return { pParent, false };
    {
    Allocator* pAllocator = reinterpret_cast<Allocator*>(sub_0000000140BB4BD0());
    auto allocate = pAllocator->table->allocate;
    SetNode_140820FB0* pNew = (SetNode_140820FB0*)allocate(pAllocator, sizeof(SetNode_140820FB0), 0x10);
    pNew->nKey = nKey;
    ++pSet->nCount;
    pNew->pParent = pParent;
    pNew->pLeft = nullptr;
    pNew->pRight = nullptr;
    pNew->bBlack = false;
    if (pParent == (SetNode_140820FB0*)pSet)
    {
        pSet->pRoot = pNew;
        pSet->pLeftmost = pNew;
        pSet->pRightmost = pNew;
    }
    else
    {
        *ppSlot = pNew;
        if (pParent == pSet->pLeftmost && ppSlot == &pParent->pLeft)
            pSet->pLeftmost = pNew;
        if (pParent == pSet->pRightmost && ppSlot == &pParent->pRight)
            pSet->pRightmost = pNew;
    }
    sub_00000001400BD060((RBNode_1400BD060**)pSet, (RBNode_1400BD060*)pNew);
    return { pNew, true };
    }
}
