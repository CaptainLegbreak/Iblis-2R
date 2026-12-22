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

extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

struct sub_00000001409AB290Strc
{
    char pad0[0x1B04];
    long volatile nRefCount;
};

struct OwnerRef_1409B3470
{
    sub_00000001409AB290Strc* pOwner;

    OwnerRef_1409B3470(const OwnerRef_1409B3470& other) : pOwner(other.pOwner)
    {
        if (pOwner)
            _InterlockedIncrement(&pOwner->nRefCount);
    }
};

extern const char g_0000000141761038[];   // 0x0000000141761038

struct Part_1409B34E0
{
    char aData[0x98];

    Part_1409B34E0(const Part_1409B34E0& other);   // 0x00000001409B34E0
};

struct Object_1409B3470
{
    const void* pVtbl;                     // +0x000
    OwnerRef_1409B3470 tOwner;             // +0x008
    Part_1409B34E0 tFirst;                 // +0x010
    Part_1409B34E0 tSecond;                // +0x0A8
    int n140;                              // +0x140

    Object_1409B3470(const Object_1409B3470& other);   // 0x00000001409B3470
};

extern const char g_00000001417615F8[];   // 0x00000001417615F8

// The mapped value: the copied object, with its own vtable, one more word and one more part.
struct ValueBase_1409C11C0 : Object_1409B3470
{
    ValueBase_1409C11C0(const ValueBase_1409C11C0& other) : Object_1409B3470(other) { pVtbl = g_00000001417615F8; }
};
struct Value_1409C11C0 : ValueBase_1409C11C0
{
    U64 n148;                              // +0x148
    Part_1409B34E0 t150;                   // +0x150

    Value_1409C11C0(const Value_1409C11C0& other) : ValueBase_1409C11C0(other), n148(other.n148), t150(other.t150)
    {
    }
};

struct Object_0000000140933190;
void sub_0000000140933190(void* pContext, Object_0000000140933190* pObject);   // 0x0000000140933190

struct MapNode_1409C11C0
{
    MapNode_1409C11C0* pParent;             // 0x00
    MapNode_1409C11C0* pLeft;               // 0x08
    MapNode_1409C11C0* pRight;              // 0x10
    bool bBlack;                            // 0x18
    U64 nKey;                               // 0x20
    Value_1409C11C0 tValue;            // 0x28
};

struct Map_1409C11C0
{
    MapNode_1409C11C0* pRoot;               // 0x00
    MapNode_1409C11C0* pLeftmost;           // 0x08
    MapNode_1409C11C0* pRightmost;          // 0x10
    U64 nUnknown18;
    U64 nCount;                             // 0x20
};

struct InsertResult_1409C11C0
{
    MapNode_1409C11C0* pNode;               // 0x00
    bool bInserted;                         // 0x08
};

// Adds a node for the key with a copy of the value unless the key is there; reports the node and whether it was added.
// 0x00000001409C11C0
InsertResult_1409C11C0* sub_00000001409C11C0(Map_1409C11C0* pMap, InsertResult_1409C11C0* pResult, const U64* pKey, const Value_1409C11C0* pValue)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    MapNode_1409C11C0* pNew = (MapNode_1409C11C0*)pAllocator->Allocate(sizeof(MapNode_1409C11C0), 0x10);
    pNew->nKey = *pKey;
    new (&pNew->tValue) Value_1409C11C0(*pValue);

    MapNode_1409C11C0* pParent = (MapNode_1409C11C0*)pMap;
    MapNode_1409C11C0** ppSlot;
    MapNode_1409C11C0* pExisting;
    MapNode_1409C11C0* pNode = pMap->pRoot;
    if (pNode)
    {
        U64 nKey = pNew->nKey;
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
        pExisting = (MapNode_1409C11C0*)sub_00000001400B0EC0((TreeNode_1400B0EC0*)pParent);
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
        if (pParent == (MapNode_1409C11C0*)pMap)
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
    sub_0000000140933190(nullptr, reinterpret_cast<Object_0000000140933190*>(pNew));
    pResult->pNode = pExisting;
    pResult->bInserted = false;
    return pResult;
}
