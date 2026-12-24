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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RBNode_1400A60F0;
void sub_00000001400A60F0(RBNode_1400A60F0** ppRoot, RBNode_1400A60F0* pNode);   // 0x00000001400A60F0
struct TreeNode_1400A00B0
{
    TreeNode_1400A00B0* pParent;
    TreeNode_1400A00B0* pLeft;
    TreeNode_1400A00B0* pRight;
    char bIsNil;
};
// Steps back to the previous node. Defined here, static, so that its registers are known, as LTCG knew them.
// 0x00000001400A00B0
static __declspec(noinline) TreeNode_1400A00B0* sub_00000001400A00B0(TreeNode_1400A00B0* pNode)
{
    TreeNode_1400A00B0* pResult;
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

struct TreeNode_140C72420; struct Tree_140C72420;
void sub_0000000140C72420(Tree_140C72420* pTree, TreeNode_140C72420* pNode);   // 0x0000000140C72420
struct Node_140C9C5B0;

struct Tree_140C9C5B0
{
    Node_140C9C5B0* CopyNodes(const Node_140C9C5B0* pSource, Node_140C9C5B0* pParent);   // 0x0000000140C9C5B0
};

struct Node_140C9C5B0
{
    Node_140C9C5B0* pParent;                // 0x00
    Node_140C9C5B0* pLeft;                  // 0x08
    Node_140C9C5B0* pRight;                 // 0x10
    unsigned char nColor;                   // 0x18
};

// A sorted map of children.
struct Children_140C9C050
{
    Node_140C9C5B0* pRoot;                  // 0x00
    Node_140C9C5B0* pLeftmost;              // 0x08
    Node_140C9C5B0* pRightmost;             // 0x10
    bool bBlack;                            // 0x18
    U64 nCount;                             // 0x20

    void Reset()
    {
        pRoot = nullptr;
        pLeftmost = (Node_140C9C5B0*)this;
        pRightmost = (Node_140C9C5B0*)this;
        nCount = 0;
    }
    Children_140C9C050()
    {
        Reset();
        bBlack = false;
    }
    Children_140C9C050(const Children_140C9C050& tOther) : Children_140C9C050()
    {
        *this = tOther;
    }
    ~Children_140C9C050() { sub_0000000140C72420((Tree_140C72420*)this, (TreeNode_140C72420*)pRoot); }
    Children_140C9C050& operator=(const Children_140C9C050& tOther)
    {
        if (this != &tOther)
        {
            sub_0000000140C72420((Tree_140C72420*)this, (TreeNode_140C72420*)pRoot);
            Reset();
            if (tOther.pRoot)
            {
                pRoot = ((Tree_140C9C5B0*)this)->CopyNodes(tOther.pRoot, (Node_140C9C5B0*)this);
                Node_140C9C5B0* p = pRoot;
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

struct Base_140C9C050                       // vtable 0x00000001416AF7B0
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

    Base_140C9C050(const Base_140C9C050& tOther) = default;
    virtual void* Slot0(unsigned int nFlags);   // 0x000000014005F160
    virtual void Slot1();                   // 0x0000000140063C80
    virtual void Slot2();                   // 0x0000000140063C80
    virtual void Slot3();                   // 0x0000000140063C80
};

struct Middle_140C9C050 : Base_140C9C050    // vtable 0x00000001416AF840
{
    bool b40;                               // 0x40

    Middle_140C9C050(const Middle_140C9C050& tOther) = default;
    virtual void Slot1();                   // 0x0000000140CA2E40
    virtual void Slot2();                   // 0x0000000140CA2F50
    virtual void Slot3();                   // 0x0000000140CA3060
};

struct Object_140C9C050 : Middle_140C9C050  // vtable 0x00000001416AF938
{
    Children_140C9C050 tChildren;           // 0x48

    Object_140C9C050(const Object_140C9C050& tOther) = default;
    virtual void* Slot0(unsigned int nFlags);   // 0x0000000140C9C540
};

struct MapNode_140C9C050
{
    MapNode_140C9C050* pParent;             // 0x00
    MapNode_140C9C050* pLeft;               // 0x08
    MapNode_140C9C050* pRight;              // 0x10
    bool bBlack;                            // 0x18
    alignas(8) unsigned char nKey;                               // 0x20
    Object_140C9C050 tValue;                // 0x28
};

struct Map_140C9C050
{
    MapNode_140C9C050* pRoot;               // 0x00
    MapNode_140C9C050* pLeftmost;           // 0x08
    MapNode_140C9C050* pRightmost;          // 0x10
    U64 nUnknown18;
    U64 nCount;                             // 0x20
};

struct InsertResult_140C9C050
{
    MapNode_140C9C050* pNode;               // 0x00
    bool bInserted;                         // 0x08
};

// Adds a node for the key with a copy of the value unless the key is there; reports the node and whether it was added.
// 0x0000000140C9C050
InsertResult_140C9C050* sub_0000000140C9C050(Map_140C9C050* pMap, InsertResult_140C9C050* pResult, const unsigned char* pKey, const Object_140C9C050* pValue)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    MapNode_140C9C050* pNew = (MapNode_140C9C050*)pAllocator->Allocate(sizeof(MapNode_140C9C050), 0x10);
    pNew->nKey = *pKey;
    new (&pNew->tValue) Object_140C9C050(*pValue);

    MapNode_140C9C050* pParent = (MapNode_140C9C050*)pMap;
    MapNode_140C9C050** ppSlot;
    MapNode_140C9C050* pExisting;
    MapNode_140C9C050* pNode = pMap->pRoot;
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
        pExisting = (MapNode_140C9C050*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent);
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
        if (pParent == (MapNode_140C9C050*)pMap)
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
        sub_00000001400A60F0((RBNode_1400A60F0**)pMap, (RBNode_1400A60F0*)pNew);
        pResult->pNode = pNew;
        pResult->bInserted = true;
        return pResult;
    }
Exists:
    pNew->tValue.tChildren.~Children_140C9C050();
    sub_0000000140B3AC60()->Free(pNew);
    pResult->pNode = pExisting;
    pResult->bInserted = false;
    return pResult;
}
