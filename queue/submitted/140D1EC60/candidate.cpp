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

struct RBNode_1400BD060;
void sub_00000001400BD060(RBNode_1400BD060** ppRoot, RBNode_1400BD060* pNode);   // 0x00000001400BD060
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

struct TreeNode_140CF2D80; struct Tree_140CF2D80;
void sub_0000000140CF2D80(Tree_140CF2D80* pTree, TreeNode_140CF2D80* pNode);   // 0x0000000140CF2D80
struct Node_140D1F1C0;

struct Tree_140D1F1C0
{
    Node_140D1F1C0* CopyNodes(const Node_140D1F1C0* pSource, Node_140D1F1C0* pParent);   // 0x0000000140D1F1C0
};

struct Node_140D1F1C0
{
    Node_140D1F1C0* pParent;                // 0x00
    Node_140D1F1C0* pLeft;                  // 0x08
    Node_140D1F1C0* pRight;                 // 0x10
    unsigned char nColor;                   // 0x18
};

// A sorted map of children.
struct Children_140D1EC60
{
    Node_140D1F1C0* pRoot;                  // 0x00
    Node_140D1F1C0* pLeftmost;              // 0x08
    Node_140D1F1C0* pRightmost;             // 0x10
    bool bBlack;                            // 0x18
    U64 nCount;                             // 0x20

    void Reset()
    {
        pRoot = nullptr;
        pLeftmost = (Node_140D1F1C0*)this;
        pRightmost = (Node_140D1F1C0*)this;
        nCount = 0;
    }
    Children_140D1EC60()
    {
        Reset();
        bBlack = false;
    }
    Children_140D1EC60(const Children_140D1EC60& tOther) : Children_140D1EC60()
    {
        *this = tOther;
    }
    ~Children_140D1EC60() { sub_0000000140CF2D80((Tree_140CF2D80*)this, (TreeNode_140CF2D80*)pRoot); }
    Children_140D1EC60& operator=(const Children_140D1EC60& tOther)
    {
        if (this != &tOther)
        {
            sub_0000000140CF2D80((Tree_140CF2D80*)this, (TreeNode_140CF2D80*)pRoot);
            Reset();
            if (tOther.pRoot)
            {
                pRoot = ((Tree_140D1F1C0*)this)->CopyNodes(tOther.pRoot, (Node_140D1F1C0*)this);
                Node_140D1F1C0* p = pRoot;
                while (p->pLeft)
                    p = p->pLeft;
                pLeftmost = p;
                p = pRoot;
                while (p->pRight)
                    p = p->pRight;
                pRightmost = p;
                nCount = tOther.nCount;
            }
        }
        return *this;
    }
};

struct Base_140D1EC60                       // vtable 0x000000014179CD28
{
    bool b08;                               // 0x08
    struct View
    {
        void* p;
        void* n;
        View(const View& tOther) : p(tOther.p), n(tOther.n) {}
    };
    View tName;                             // 0x10
    void* p20;                              // 0x20
    bool b28;                               // 0x28
    View tText;                             // 0x30

    Base_140D1EC60(const Base_140D1EC60& tOther) = default;
    virtual void* Slot0(unsigned int nFlags);   // 0x000000014005F380
    virtual void Slot1();                   // 0x000000014005F410
    virtual void Slot2();                   // 0x000000014005F410
    virtual void Slot3();                   // 0x000000014005F410
};

struct Middle_140D1EC60 : Base_140D1EC60    // vtable 0x000000014179CEF8
{
    bool b40;                               // 0x40

    Middle_140D1EC60(const Middle_140D1EC60& tOther) = default;
    virtual void Slot1();                   // 0x0000000140D25A50
    virtual void Slot2();                   // 0x0000000140D25B60
    virtual void Slot3();                   // 0x0000000140D25C70
};

struct Object_140D1EC60 : Middle_140D1EC60  // vtable 0x000000014179CE68
{
    Children_140D1EC60 tChildren;           // 0x48

    Object_140D1EC60(const Object_140D1EC60& tOther) = default;
    virtual void* Slot0(unsigned int nFlags);   // 0x0000000140D1F150
};

struct MapNode_140D1EC60
{
    MapNode_140D1EC60* pParent;             // 0x00
    MapNode_140D1EC60* pLeft;               // 0x08
    MapNode_140D1EC60* pRight;              // 0x10
    bool bBlack;                            // 0x18
    alignas(8) unsigned char nKey;                               // 0x20
    Object_140D1EC60 tValue;                // 0x28
};

struct Map_140D1EC60
{
    MapNode_140D1EC60* pRoot;               // 0x00
    MapNode_140D1EC60* pLeftmost;           // 0x08
    MapNode_140D1EC60* pRightmost;          // 0x10
    U64 nUnknown18;
    U64 nCount;                             // 0x20
};

struct InsertResult_140D1EC60
{
    MapNode_140D1EC60* pNode;               // 0x00
    bool bInserted;                         // 0x08
};

// Adds a node for the key with a copy of the value unless the key is there; reports the node and whether it was added.
// 0x0000000140D1EC60
InsertResult_140D1EC60* sub_0000000140D1EC60(Map_140D1EC60* pMap, InsertResult_140D1EC60* pResult, const unsigned char* pKey, const Object_140D1EC60* pValue)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    MapNode_140D1EC60* pNew = (MapNode_140D1EC60*)pAllocator->Allocate(sizeof(MapNode_140D1EC60), 0x10);
    pNew->nKey = *pKey;
    new (&pNew->tValue) Object_140D1EC60(*pValue);

    MapNode_140D1EC60* pParent = (MapNode_140D1EC60*)pMap;
    MapNode_140D1EC60** ppSlot;
    MapNode_140D1EC60* pExisting;
    MapNode_140D1EC60* pNode = pMap->pRoot;
    if (pNode)
    {
        unsigned char nKey = pNew->nKey;
        unsigned char nNodeKey;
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
        pExisting = (MapNode_140D1EC60*)sub_00000001400B0EC0((TreeNode_1400B0EC0*)pParent);
        if (pExisting->nKey >= pNew->nKey)
            goto Exists;
    }
    ppSlot = &pParent->pLeft;
    pExisting = pParent;
Found:
    if (ppSlot)
    {
        ++pMap->nCount;
        pNew->pParent = pParent;
        pNew->pLeft = nullptr;
        pNew->pRight = nullptr;
        pNew->bBlack = false;
        if (pParent == (MapNode_140D1EC60*)pMap)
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
        pResult->pNode = pNew;
        pResult->bInserted = true;
        return pResult;
    }
Exists:
    pNew->tValue.tChildren.~Children_140D1EC60();
    sub_0000000140BB4BD0()->Free(pNew);
    pResult->pNode = pExisting;
    pResult->bInserted = false;
    return pResult;
}
