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

struct Object_140C9C660
{
    char aData[0x48];
    char tList[0x18];                       // 0x48
    void* p60;                              // 0x60

    Object_140C9C660(const Object_140C9C660& other);   // 0x0000000140C9C660
};
struct Array_140BDC5E0;
void sub_0000000140BDC5E0(Array_140BDC5E0* pArray);   // 0x0000000140BDC5E0

struct MapNode_140CA47C0
{
    MapNode_140CA47C0* pParent;             // 0x00
    MapNode_140CA47C0* pLeft;               // 0x08
    MapNode_140CA47C0* pRight;              // 0x10
    bool bBlack;                            // 0x18
    alignas(8) unsigned char nKey;                               // 0x20
    Object_140C9C660 tValue;                // 0x28
};

struct Map_140CA47C0
{
    MapNode_140CA47C0* pRoot;               // 0x00
    MapNode_140CA47C0* pLeftmost;           // 0x08
    MapNode_140CA47C0* pRightmost;          // 0x10
    U64 nUnknown18;
    U64 nCount;                             // 0x20
};

struct InsertResult_140CA47C0
{
    MapNode_140CA47C0* pNode;               // 0x00
    bool bInserted;                         // 0x08
};

// Adds a node for the key with a copy of the value unless the key is there; reports the node and whether it was added.
// 0x0000000140CA47C0
InsertResult_140CA47C0* sub_0000000140CA47C0(Map_140CA47C0* pMap, InsertResult_140CA47C0* pResult, const unsigned char* pKey, const Object_140C9C660* pValue)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    MapNode_140CA47C0* pNew = (MapNode_140CA47C0*)pAllocator->Allocate(sizeof(MapNode_140CA47C0), 0x10);
    pNew->nKey = *pKey;
    new (&pNew->tValue) Object_140C9C660(*pValue);

    MapNode_140CA47C0* pParent = (MapNode_140CA47C0*)pMap;
    MapNode_140CA47C0** ppSlot;
    MapNode_140CA47C0* pExisting;
    MapNode_140CA47C0* pNode = pMap->pRoot;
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
        pExisting = (MapNode_140CA47C0*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent);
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
        if (pParent == (MapNode_140CA47C0*)pMap)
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
    sub_0000000140BDC5E0((Array_140BDC5E0*)pNew->tValue.tList);
    sub_0000000140B3AC60()->Free(pNew);
    pResult->pNode = pExisting;
    pResult->bInserted = false;
    return pResult;
}
