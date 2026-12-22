// Emplaces a byte key and a copy of an object into a red-black tree map: the node is built first; when the key is
// already there the new node is torn down again. Returns the node and whether it was inserted.
typedef unsigned long long U64;
struct Allocator;
struct AllocatorTable { void (*slot0)(); void* (*allocate)(Allocator*, U64, U64); };
struct Allocator { const AllocatorTable* table; };
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RBNode_1400BD060;
void sub_00000001400BD060(RBNode_1400BD060** ppRoot, RBNode_1400BD060* pNode);   // 0x00000001400BD060
struct TreeNode_1400B0EC0;
TreeNode_1400B0EC0* sub_00000001400B0EC0(TreeNode_1400B0EC0* pNode);   // 0x00000001400B0EC0

struct Object_140D1F270;
Object_140D1F270* sub_0000000140D1F270(Object_140D1F270* pThis, const Object_140D1F270* pOther);   // 0x0000000140D1F270
struct Array_140CF2DF0;
void sub_0000000140CF2DF0(Array_140CF2DF0* pArray);   // 0x0000000140CF2DF0

struct MapNode_140D273D0
{
    MapNode_140D273D0* pParent;             // 0x00
    MapNode_140D273D0* pLeft;               // 0x08
    MapNode_140D273D0* pRight;              // 0x10
    bool bBlack;                            // 0x18
    char pad19[7];
    unsigned char nKey;                     // 0x20
    char pad21[7];
    char aValue[0x68];                      // 0x28
};

struct Map_140D273D0
{
    MapNode_140D273D0* pRoot;               // 0x00
    MapNode_140D273D0* pLeftmost;           // 0x08
    MapNode_140D273D0* pRightmost;          // 0x10
    U64 nUnknown18;
    U64 nCount;                             // 0x20
};

struct EmplaceResult_140D273D0
{
    MapNode_140D273D0* pNode;
    bool bInserted;
};

struct MapOwner_140D273D0 : Map_140D273D0
{
    EmplaceResult_140D273D0 Emplace(const unsigned char& nKey, const Object_140D1F270& tValue);
};

// 0x0000000140D273D0
EmplaceResult_140D273D0 MapOwner_140D273D0::Emplace(const unsigned char& nKey, const Object_140D1F270& tValue)
{
    Allocator* pAllocator = reinterpret_cast<Allocator*>(sub_0000000140BB4BD0());
    MapNode_140D273D0* pNew = (MapNode_140D273D0*)pAllocator->table->allocate(pAllocator, sizeof(MapNode_140D273D0), 0x10);
    pNew->nKey = nKey;
    sub_0000000140D1F270((Object_140D1F270*)pNew->aValue, &tValue);

    MapNode_140D273D0* pParent = (MapNode_140D273D0*)this;
    MapNode_140D273D0* pFound;
    MapNode_140D273D0** ppSlot;
    MapNode_140D273D0* pNode = pRoot;
    if (pNode)
    {
        unsigned char nNodeKey;
        do
        {
            nNodeKey = pNode->nKey;
            pParent = pNode;
            pNode = pNew->nKey < nNodeKey ? pNode->pLeft : pNode->pRight;
        } while (pNode);
        if (pNew->nKey >= nNodeKey)
        {
            pFound = pParent;
            if (pNew->nKey <= nNodeKey)
                goto Duplicate;
            ppSlot = &pParent->pRight;
            goto Link;
        }
    }
    if (pParent != pLeftmost)
    {
        pFound = (MapNode_140D273D0*)sub_00000001400B0EC0((TreeNode_1400B0EC0*)pParent);
        if (pFound->nKey >= pNew->nKey)
            goto Duplicate;
    }
    ppSlot = &pParent->pLeft;
    pFound = pParent;
Link:
    if (ppSlot)
    {
        ++nCount;
        pNew->pParent = pParent;
        pNew->pLeft = nullptr;
        pNew->pRight = nullptr;
        pNew->bBlack = false;
        if (pParent == (MapNode_140D273D0*)this)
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
        return { pNew, true };
    }
Duplicate:
    sub_0000000140CF2DF0((Array_140CF2DF0*)&pNew->aValue[0x48]);
    sub_0000000140BB4BD0()->Free(pNew);
    return { pFound, false };
}
