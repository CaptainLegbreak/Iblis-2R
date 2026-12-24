#include <new>
using U64 = unsigned long long;

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct AllocatorSlots
{
    void* pfSlot0;
    void* (*pfAllocate)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
};
// Reads the slot first, then calls it.
inline void* Allocate16(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorSlots**>(pAllocator))->pfAllocate;
    return pfAllocate(pAllocator, nSize, 16);
}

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

// Defined here, static, so that its registers are known, as LTCG knew them.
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
struct TreeNode_1400B0EC0
{
    TreeNode_1400B0EC0* pParent;
    TreeNode_1400B0EC0* pLeft;
    TreeNode_1400B0EC0* pRight;
    char bIsNil;
};
// Steps back to the previous node. Defined here, static, so that its registers are known, as LTCG knew them.
// 0x00000001400B0EC0
static __declspec(noinline) TreeNode_1400B0EC0* sub_00000001400B0EC0(TreeNode_1400B0EC0* pNode)
{
    TreeNode_1400B0EC0* pResult;
    if (!pNode->bIsNil && pNode->pParent->pParent == pNode)
    {
        pResult = pNode->pRight;
    }
    else if (pNode->pLeft)
    {
        pResult = pNode->pLeft;
        while (pResult->pRight)
            pResult = pResult->pRight;
    }
    else
    {
        while (pNode == (pResult = pNode->pParent)->pLeft)
            pNode = pResult;
    }
    return pResult;
}


struct Value_1414F1420
{
    void* p00;                              // 0x00
};
struct MapNode_1414F1420
{
    MapNode_1414F1420* pParent;             // 0x00
    MapNode_1414F1420* pLeft;               // 0x08
    MapNode_1414F1420* pRight;              // 0x10
    bool bBlack;                            // 0x18
    U64 nKey;                               // 0x20
    Value_1414F1420 tValue;                 // 0x28
};
struct InsertResult_1414F1420
{
    MapNode_1414F1420* pNode;               // 0x00
    bool bInserted;                         // 0x08
    InsertResult_1414F1420(MapNode_1414F1420* const& p, const bool& b) : pNode(p), bInserted(b) {}
};
struct Map_1414F1420
{
    MapNode_1414F1420* pRoot;               // 0x00
    MapNode_1414F1420* pLeftmost;           // 0x08
    MapNode_1414F1420* pRightmost;          // 0x10
    U64 nUnknown18;
    U64 nCount;                             // 0x20

    Value_1414F1420* Get(const U64* pKey);
};
// The value for a key; a key that is not there gets a node with an empty value.
// 0x00000001414F1420
Value_1414F1420* Map_1414F1420::Get(const U64* pKey)
{
    Map_1414F1420* const pMap = this;
    MapNode_1414F1420* pParent = (MapNode_1414F1420*)pMap;
    MapNode_1414F1420** ppSlot;
    MapNode_1414F1420* pExisting;
    MapNode_1414F1420* pNode = pMap->pRoot;
    if (pNode)
    {
        const U64 nKey = *pKey;
        U64 nNodeKey;
        do
        {
            nNodeKey = pNode->nKey;
            pParent = pNode;
            pNode = nKey < nNodeKey ? pNode->pLeft : pNode->pRight;
        } while (pNode);
        if (nKey >= nNodeKey)
        {
            pExisting = pParent;
            if (nKey <= nNodeKey)
                goto Exists;
            ppSlot = &pParent->pRight;
            goto Found;
        }
    }
    if (pParent != pMap->pLeftmost)
    {
        pExisting = (MapNode_1414F1420*)sub_00000001400B0EC0((TreeNode_1400B0EC0*)pParent);
        if (pExisting->nKey >= *pKey)
            goto Exists;
    }
    ppSlot = &pParent->pLeft;
    pExisting = pParent;
Found:
    if (ppSlot)
    {
        MapNode_1414F1420* pNew = (MapNode_1414F1420*)Allocate16(sizeof(MapNode_1414F1420));
        pNew->nKey = *pKey;
        pNew->tValue.p00 = nullptr;
        ++pMap->nCount;
        pNew->pParent = pParent;
        pNew->pLeft = nullptr;
        pNew->pRight = nullptr;
        pNew->bBlack = false;
        if (pParent == (MapNode_1414F1420*)pMap)
        {
            pMap->pRoot = pNew;
            pMap->pLeftmost = pNew;
        }
        else
        {
            *ppSlot = pNew;
            if (pParent == pMap->pLeftmost && ppSlot == &pParent->pLeft)
                pMap->pLeftmost = pNew;
            if (pParent == pMap->pRightmost && ppSlot == &pParent->pRight)
                pMap->pRightmost = pNew;
            goto Linked;
        }
        pMap->pRightmost = pNew;
    Linked:
        sub_00000001400BD060((RBNode_1400BD060**)pMap, (RBNode_1400BD060*)pNew);
        pExisting = pNew;
    }
Exists:
    return &pExisting->tValue;
}
