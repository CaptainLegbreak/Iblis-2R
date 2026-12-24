using U64 = unsigned long long;


struct Allocator;
struct AllocatorTable { void (*slot0)(); void* (*allocate)(Allocator*, U64, U64); };
struct Allocator { const AllocatorTable* table; };
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RBNode_1400A60F0;
void sub_00000001400A60F0(RBNode_1400A60F0** ppRoot, RBNode_1400A60F0* pNode);   // 0x00000001400A60F0
struct TreeNode_1400A00B0;
TreeNode_1400A00B0* sub_00000001400A00B0(TreeNode_1400A00B0* pNode);   // 0x00000001400A00B0


struct SetNode_1407AFE90
{
    SetNode_1407AFE90* pParent;             // 0x00
    SetNode_1407AFE90* pLeft;               // 0x08
    SetNode_1407AFE90* pRight;              // 0x10
    bool bBlack;                            // 0x18
    long long nKey;                         // 0x20
};

struct Set_1407AFE90
{
    SetNode_1407AFE90* pRoot;               // 0x00
    SetNode_1407AFE90* pLeftmost;           // 0x08
    SetNode_1407AFE90* pRightmost;          // 0x10
    U64 nUnknown18;
    U64 nCount;                             // 0x20

    struct InsertResult_1407AFE90 Insert(const long long& nKey);
};

struct InsertResult_1407AFE90
{
    SetNode_1407AFE90* pNode;
    bool bInserted;
};

// Adds the key to a set of 64-bit integers unless it is already there; returns the key's node and whether it was
// added.
// 0x00000001407AFE90
InsertResult_1407AFE90 Set_1407AFE90::Insert(const long long& nKey)
{
    Set_1407AFE90* pSet = this;
    SetNode_1407AFE90* pParent = (SetNode_1407AFE90*)pSet;
    SetNode_1407AFE90** ppSlot;
    SetNode_1407AFE90* pNode = pSet->pRoot;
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
        SetNode_1407AFE90* pPrev = (SetNode_1407AFE90*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent);
        if (pPrev->nKey >= nKey)
            return { pPrev, false };
    }
    ppSlot = &pParent->pLeft;
Found:
    if (!ppSlot)
        return { pParent, false };
    {
    Allocator* pAllocator = reinterpret_cast<Allocator*>(sub_0000000140B3AC60());
    auto allocate = pAllocator->table->allocate;
    SetNode_1407AFE90* pNew = (SetNode_1407AFE90*)allocate(pAllocator, sizeof(SetNode_1407AFE90), 0x10);
    pNew->nKey = nKey;
    ++pSet->nCount;
    pNew->pParent = pParent;
    pNew->pLeft = nullptr;
    pNew->pRight = nullptr;
    pNew->bBlack = false;
    if (pParent == (SetNode_1407AFE90*)pSet)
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
    sub_00000001400A60F0((RBNode_1400A60F0**)pSet, (RBNode_1400A60F0*)pNew);
    return { pNew, true };
    }
}
