// A map from a two-part range key to a 24-byte value: finds the node for the key or inserts a zeroed one, and
// returns its value. Keys are ordered only when both halves are smaller.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct TreeNode_1400A00B0;
TreeNode_1400A00B0* sub_00000001400A00B0(TreeNode_1400A00B0* pNode);   // 0x00000001400A00B0

struct RBNode_1400A60F0
{
    RBNode_1400A60F0* pParent;      // 0x00
    RBNode_1400A60F0* pLeft;        // 0x08
    RBNode_1400A60F0* pRight;       // 0x10
    bool bBlack;                    // 0x18
};

static inline void RotateLeft_1400A60F0(RBNode_1400A60F0** ppRoot, RBNode_1400A60F0* pNode)
{
    RBNode_1400A60F0* pChild = pNode->pRight;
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

static inline void RotateRight_1400A60F0(RBNode_1400A60F0** ppRoot, RBNode_1400A60F0* pNode)
{
    RBNode_1400A60F0* pChild = pNode->pLeft;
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

namespace
{
// The verified rebalance, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x00000001400A60F0
__declspec(noinline) void sub_00000001400A60F0(RBNode_1400A60F0** ppRoot, RBNode_1400A60F0* pNode)
{
    while (pNode != *ppRoot && !pNode->pParent->bBlack)
    {
        RBNode_1400A60F0* pGrand = pNode->pParent->pParent;
        if (pNode->pParent == pGrand->pLeft)
        {
            RBNode_1400A60F0* pUncle = pGrand->pRight;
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
                    RotateLeft_1400A60F0(ppRoot, pNode);
                }
                pNode->pParent->bBlack = true;
                pGrand->bBlack = false;
                RotateRight_1400A60F0(ppRoot, pGrand);
            }
        }
        else
        {
            RBNode_1400A60F0* pUncle = pGrand->pLeft;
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
                    RotateRight_1400A60F0(ppRoot, pNode);
                }
                pNode->pParent->bBlack = true;
                pGrand->bBlack = false;
                RotateLeft_1400A60F0(ppRoot, pGrand);
            }
        }
    }
    (*ppRoot)->bBlack = true;
}
}

struct Key_1409ED590
{
    unsigned long long nBegin;
    unsigned long long nEnd;
};

inline bool Less_1409ED590(const Key_1409ED590& tLeft, const Key_1409ED590& tRight)
{
    return tLeft.nBegin < tRight.nBegin && tLeft.nEnd < tRight.nEnd;
}

struct Value_1409ED590
{
    unsigned long long a;
    unsigned long long b;
    unsigned long long c;
};

struct Node_1409ED590
{
    Node_1409ED590* pParent;                // 0x00
    Node_1409ED590* pLeft;                  // 0x08
    Node_1409ED590* pRight;                 // 0x10
    bool bBlack;                            // 0x18
    Key_1409ED590 tKey;                     // 0x20
    Value_1409ED590 tValue;                 // 0x30
};

struct Map_1409ED590
{
    Node_1409ED590* pRoot;                  // 0x00
    Node_1409ED590* pLeftmost;              // 0x08
    Node_1409ED590* pRightmost;             // 0x10
    void* p18;                              // 0x18
    unsigned long long nSize;               // 0x20
};

inline Node_1409ED590* FindOrInsert_1409ED590(Map_1409ED590* pMap, const Key_1409ED590& tKey)
{
    Node_1409ED590* pParent = (Node_1409ED590*)pMap;
    Node_1409ED590** ppSlot;
    Node_1409ED590* pNode = pMap->pRoot;
    if (pNode)
    {
        bool bLeft;
        do
        {
            pParent = pNode;
            bLeft = Less_1409ED590(tKey, pParent->tKey);
            pNode = bLeft ? pParent->pLeft : pParent->pRight;
        } while (pNode);
        if (!bLeft)
        {
            if (!Less_1409ED590(pParent->tKey, tKey))
                return pParent;
            ppSlot = &pParent->pRight;
            goto Found;
        }
    }
    if (pParent != pMap->pLeftmost)
    {
        Node_1409ED590* pPrev = (Node_1409ED590*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent);
        if (!Less_1409ED590(pPrev->tKey, tKey))
            return pPrev;
    }
    ppSlot = &pParent->pLeft;
Found:
    if (!ppSlot)
        return pParent;
    Node_1409ED590* pNew = (Node_1409ED590*)sub_0000000140B3AC60()->Alloc(sizeof(Node_1409ED590), 0x10);
    pNew->tKey = tKey;
    pNew->tValue.a = 0;
    pNew->tValue.b = 0;
    pNew->tValue.c = 0;
    ++pMap->nSize;
    pNew->pParent = pParent;
    pNew->pLeft = nullptr;
    pNew->pRight = nullptr;
    pNew->bBlack = false;
    if (pParent == (Node_1409ED590*)pMap)
    {
        pMap->pRoot = pNew;
        pMap->pLeftmost = pNew;
        pMap->pRightmost = pNew;
    }
    else
    {
        *ppSlot = pNew;
        if (pParent == pMap->pLeftmost && ppSlot == &pParent->pLeft)
            pMap->pLeftmost = pNew;
        if (pParent == pMap->pRightmost && ppSlot == &pParent->pRight)
            pMap->pRightmost = pNew;
    }
    sub_00000001400A60F0((RBNode_1400A60F0**)pMap, (RBNode_1400A60F0*)pNew);
    return pNew;
}

// 0x00000001409ED590
Value_1409ED590* sub_00000001409ED590(Map_1409ED590* pMap, const Key_1409ED590& tKey)
{
    return &FindOrInsert_1409ED590(pMap, tKey)->tValue;
}
