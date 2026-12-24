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

extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

struct sub_0000000140938640Strc
{
    char pad0[0x1B04];
    long volatile nRefCount;
};

struct OwnerRef_140940820
{
    sub_0000000140938640Strc* pOwner;

    OwnerRef_140940820(const OwnerRef_140940820& other) : pOwner(other.pOwner)
    {
        if (pOwner)
            _InterlockedIncrement(&pOwner->nRefCount);
    }
};

extern const char g_0000000141673DE8[];   // 0x0000000141673DE8

struct Part_140940890
{
    char aData[0x98];

    Part_140940890(const Part_140940890& other);   // 0x0000000140940890
};

struct Object_140940820
{
    const void* pVtbl;                     // +0x000
    OwnerRef_140940820 tOwner;             // +0x008
    Part_140940890 tFirst;                 // +0x010
    Part_140940890 tSecond;                // +0x0A8
    int n140;                              // +0x140

    Object_140940820(const Object_140940820& other);   // 0x0000000140940820
};

extern const char g_0000000141674810[];   // 0x0000000141674810

// The mapped value: the copied object, with its own vtable and one more part.
struct ValueBase_14095C540 : Object_140940820
{
    ValueBase_14095C540(const ValueBase_14095C540& other) : Object_140940820(other) { pVtbl = g_0000000141674810; }
};
struct Value_14095C540 : ValueBase_14095C540
{
    Part_140940890 t148;                   // +0x148

    Value_14095C540(const Value_14095C540& other) : ValueBase_14095C540(other), t148(other.t148) {}
};

struct Object_1408C19A0;
void sub_00000001408C19A0(void* pUnused, Object_1408C19A0* pObject);   // 0x00000001408C19A0

struct MapNode_14095C540
{
    MapNode_14095C540* pParent;             // 0x00
    MapNode_14095C540* pLeft;               // 0x08
    MapNode_14095C540* pRight;              // 0x10
    bool bBlack;                            // 0x18
    U64 nKey;                               // 0x20
    Value_14095C540 tValue;                // 0x28
};

struct Map_14095C540
{
    MapNode_14095C540* pRoot;               // 0x00
    MapNode_14095C540* pLeftmost;           // 0x08
    MapNode_14095C540* pRightmost;          // 0x10
    U64 nUnknown18;
    U64 nCount;                             // 0x20
};

struct InsertResult_14095C540
{
    MapNode_14095C540* pNode;               // 0x00
    bool bInserted;                         // 0x08
};

// Adds a node for the key with a copy of the value unless the key is there; reports the node and whether it was added.
// 0x000000014095C540
InsertResult_14095C540* sub_000000014095C540(Map_14095C540* pMap, InsertResult_14095C540* pResult, const U64* pKey, const Value_14095C540* pValue)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    MapNode_14095C540* pNew = (MapNode_14095C540*)pAllocator->Allocate(sizeof(MapNode_14095C540), 0x10);
    pNew->nKey = *pKey;
    new (&pNew->tValue) Value_14095C540(*pValue);

    MapNode_14095C540* pParent = (MapNode_14095C540*)pMap;
    MapNode_14095C540** ppSlot;
    MapNode_14095C540* pExisting;
    MapNode_14095C540* pNode = pMap->pRoot;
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
        pExisting = (MapNode_14095C540*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent);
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
        if (pParent == (MapNode_14095C540*)pMap)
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
    sub_00000001408C19A0(nullptr, reinterpret_cast<Object_1408C19A0*>(pNew));
    pResult->pNode = pExisting;
    pResult->bInserted = false;
    return pResult;
}
