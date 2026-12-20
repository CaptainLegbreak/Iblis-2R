using U64 = unsigned long long;

struct Allocator;
struct AllocatorTable { void (*slot0)(); void* (*allocate)(Allocator*, U64, U64); };
struct Allocator { const AllocatorTable* table; };
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Restores the red-black properties of a tree after pNode was inserted red: recolours while the parent and the
// uncle are red, otherwise rotates around the grandparent; the root ends black.
struct RBNode_1400BD060
{
    RBNode_1400BD060* pParent;      // 0x00
    RBNode_1400BD060* pLeft;        // 0x08
    RBNode_1400BD060* pRight;       // 0x10
    bool bBlack;                    // 0x18
};

static inline void RotateLeft_1400BD060(RBNode_1400BD060** ppRoot, RBNode_1400BD060* pNode)
{
    RBNode_1400BD060* pChild = pNode->pRight;
    pNode->pRight = pChild->pLeft;
    if (pChild->pLeft)
        pChild->pLeft->pParent = pNode;
    pChild->pParent = pNode->pParent;
    if (pNode == *ppRoot)
        *ppRoot = pChild;
    else if (pNode == pNode->pParent->pLeft)
        pNode->pParent->pLeft = pChild;
    else
        pNode->pParent->pRight = pChild;
    pChild->pLeft = pNode;
    pNode->pParent = pChild;
}

static inline void RotateRight_1400BD060(RBNode_1400BD060** ppRoot, RBNode_1400BD060* pNode)
{
    RBNode_1400BD060* pChild = pNode->pLeft;
    pNode->pLeft = pChild->pRight;
    if (pChild->pRight)
        pChild->pRight->pParent = pNode;
    pChild->pParent = pNode->pParent;
    if (pNode == *ppRoot)
        *ppRoot = pChild;
    else if (pNode == pNode->pParent->pRight)
        pNode->pParent->pRight = pChild;
    else
        pNode->pParent->pLeft = pChild;
    pChild->pRight = pNode;
    pNode->pParent = pChild;
}

// 0x00000001400BD060
static __declspec(noinline) void sub_00000001400BD060(RBNode_1400BD060** ppRoot, RBNode_1400BD060* pNode)
{
    while (pNode != *ppRoot && !pNode->pParent->bBlack)
    {
        RBNode_1400BD060* pGrand = pNode->pParent->pParent;
        if (pNode->pParent == pGrand->pLeft)
        {
            RBNode_1400BD060* pUncle = pGrand->pRight;
            if (pUncle && !pUncle->bBlack)
            {
                pNode->pParent->bBlack = true;
                pUncle->bBlack = true;
                pGrand->bBlack = false;
                pNode = pGrand;
            }
            else
            {
                if (pNode == pNode->pParent->pRight)
                {
                    pNode = pNode->pParent;
                    RotateLeft_1400BD060(ppRoot, pNode);
                }
                pNode->pParent->bBlack = true;
                pGrand->bBlack = false;
                RotateRight_1400BD060(ppRoot, pGrand);
            }
        }
        else
        {
            RBNode_1400BD060* pUncle = pGrand->pLeft;
            if (pUncle && !pUncle->bBlack)
            {
                pNode->pParent->bBlack = true;
                pUncle->bBlack = true;
                pGrand->bBlack = false;
                pNode = pGrand;
            }
            else
            {
                if (pNode == pNode->pParent->pLeft)
                {
                    pNode = pNode->pParent;
                    RotateRight_1400BD060(ppRoot, pNode);
                }
                pNode->pParent->bBlack = true;
                pGrand->bBlack = false;
                RotateLeft_1400BD060(ppRoot, pGrand);
            }
        }
    }
    (*ppRoot)->bBlack = true;
}
struct TreeNode_1400B0EC0;
TreeNode_1400B0EC0* sub_00000001400B0EC0(TreeNode_1400B0EC0* pNode);   // 0x00000001400B0EC0

struct MapNode_1414F1420
{
    MapNode_1414F1420* pParent;             // 0x00
    MapNode_1414F1420* pLeft;               // 0x08
    MapNode_1414F1420* pRight;              // 0x10
    bool bBlack;                            // 0x18
    U64 nKey;                               // 0x20
    U64 nValue;                             // 0x28
};

struct Map_1414F1420
{
    MapNode_1414F1420* pRoot;               // 0x00
    MapNode_1414F1420* pLeftmost;           // 0x08
    MapNode_1414F1420* pRightmost;          // 0x10
    U64 nUnknown18;
    U64 nCount;                             // 0x20

    MapNode_1414F1420* Emplace(const U64& rKey);
    U64& operator[](const U64& rKey);
};

inline MapNode_1414F1420* Map_1414F1420::Emplace(const U64& rKey)
{
    MapNode_1414F1420* pParent = (MapNode_1414F1420*)this;
    MapNode_1414F1420** ppSlot;
    MapNode_1414F1420* pNode = pRoot;
    if (pNode)
    {
        U64 nNodeKey;
        do
        {
            nNodeKey = pNode->nKey;
            pParent = pNode;
            pNode = rKey < nNodeKey ? pNode->pLeft : pNode->pRight;
        } while (pNode);
        if (rKey >= nNodeKey)
        {
            pNode = pParent;
            if (rKey <= nNodeKey)
                return pNode;
            ppSlot = &pParent->pRight;
            goto Found;
        }
    }
    if (pParent != pLeftmost)
    {
        pNode = (MapNode_1414F1420*)sub_00000001400B0EC0((TreeNode_1400B0EC0*)pParent);
        if (pNode->nKey >= rKey)
            return pNode;
    }
    ppSlot = &pParent->pLeft;
    pNode = pParent;
Found:
    if (!ppSlot)
        return pNode;
    {
        Allocator* pAllocator = reinterpret_cast<Allocator*>(sub_0000000140BB4BD0());
        auto allocate = pAllocator->table->allocate;
        MapNode_1414F1420* pNew = (MapNode_1414F1420*)allocate(pAllocator, sizeof(MapNode_1414F1420), 0x10);
        pNew->nKey = rKey;
        pNew->nValue = 0;
        ++nCount;
        pNew->pParent = pParent;
        pNew->pLeft = nullptr;
        pNew->pRight = nullptr;
        pNew->bBlack = false;
        if (pParent == (MapNode_1414F1420*)this)
        {
            pRoot = pNew;
            pLeftmost = pNew;
            pRightmost = pNew;
        }
        else
        {
            *ppSlot = pNew;
            if (pParent == pLeftmost && ppSlot == &pParent->pLeft)
                pLeftmost = pNew;
            if (pParent == pRightmost && ppSlot == &pParent->pRight)
                pRightmost = pNew;
        }
        sub_00000001400BD060((RBNode_1400BD060**)this, (RBNode_1400BD060*)pNew);
        pNode = pNew;
    }
    return pNode;
}

// The value stored under the key, inserted as zero when missing.
// 0x00000001414F1420
U64& Map_1414F1420::operator[](const U64& rKey)
{
    return Emplace(rKey)->nValue;
}
