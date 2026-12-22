// operator[] on a map keyed by a 64-bit id: finds the key's node, or inserts one with a default record; returns the record.
#include <new>
using U64 = unsigned long long;

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pfUnk00)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
    void (*pfUnk10)();
    void (*pfUnk18)();
    void (*pfFree)(DamageAllocator* pAllocator, void* pMemory);
};
struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};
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


struct TreeNode_1400B0EC0
{
    TreeNode_1400B0EC0* pParent;
    TreeNode_1400B0EC0* pLeft;
    TreeNode_1400B0EC0* pRight;
    char bIsNil;
};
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

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_140035890()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000Full;
        *pData = 0;
    }
};

struct Text_140C69950
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18

    Text_140C69950()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        *pData = 0;
    }
};

extern void* g_00000001417CE390[];   // 0x00000001417CE390

struct List_140C69950
{
    void** pVtbl;                   // 0x00
    void* p08;                      // 0x08
    void* p10;                      // 0x10
    void* p18;                      // 0x18
    void* p20;                      // 0x20
    void* p28;                      // 0x28
    Text_140C69950 tText;           // 0x30

    List_140C69950() : pVtbl(g_00000001417CE390), p08(nullptr), p10(nullptr), p18(nullptr), p20(nullptr) {}
};

struct Record_140C69950
{
    U64 n00;                        // 0x00
    String_140035890 tName;         // 0x08
    List_140C69950 tList;           // 0x30
};

struct Pair_140C69950
{
    U64 first;                      // 0x00
    Record_140C69950 second;        // 0x08

    Pair_140C69950(const U64& nKey) : first(nKey), second() {}
};

struct MapNode_140C69950
{
    MapNode_140C69950* pParent;     // 0x00
    MapNode_140C69950* pLeft;       // 0x08
    MapNode_140C69950* pRight;      // 0x10
    bool bBlack;                    // 0x18
    Pair_140C69950 tPair;           // 0x20
};
static_assert(sizeof(MapNode_140C69950) == 0xB0, "node");

struct Map_140C69950
{
    MapNode_140C69950* pRoot;               // 0x00
    MapNode_140C69950* pLeftmost;           // 0x08
    MapNode_140C69950* pRightmost;          // 0x10
    U64 nUnknown18;
    U64 nCount;                             // 0x20

    Record_140C69950& operator[](const U64& nKey);
};

// 0x0000000140C69950
Record_140C69950& Map_140C69950::operator[](const U64& nKey)
{
    MapNode_140C69950* pParent = (MapNode_140C69950*)this;
    MapNode_140C69950** ppSlot;
    MapNode_140C69950* pExisting;
    MapNode_140C69950* pNode = pRoot;
    if (pNode)
    {
        U64 nNodeKey;
        do
        {
            nNodeKey = pNode->tPair.first;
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
    if (pParent != pLeftmost)
    {
        pExisting = (MapNode_140C69950*)sub_00000001400B0EC0((TreeNode_1400B0EC0*)pParent);
        if (pExisting->tPair.first >= nKey)
            goto Exists;
    }
    ppSlot = &pParent->pLeft;
    pExisting = pParent;
Found:
    if (ppSlot)
    {
        DamageAllocator* pAllocator = (DamageAllocator*)sub_0000000140BB4BD0();
        auto pfAlloc = pAllocator->pVTable->pfAlloc;
        MapNode_140C69950* pNew = (MapNode_140C69950*)pfAlloc(pAllocator, sizeof(MapNode_140C69950), 0x10);
        new (&pNew->tPair) Pair_140C69950(nKey);
        ++nCount;
        pNew->pParent = pParent;
        pNew->pLeft = nullptr;
        pNew->pRight = nullptr;
        pNew->bBlack = false;
        if (pParent == (MapNode_140C69950*)this)
        {
            pRoot = pNew;
            pLeftmost = pNew;
        }
        else
        {
            *ppSlot = pNew;
            if (pParent == pLeftmost && ppSlot == &pParent->pLeft)
                pLeftmost = pNew;
            if (pParent == pRightmost && ppSlot == &pParent->pRight)
                pRightmost = pNew;
            goto Linked;
        }
        pRightmost = pNew;
    Linked:
        sub_00000001400BD060((RBNode_1400BD060**)this, (RBNode_1400BD060*)pNew);
        return pNew->tPair.second;
    }
Exists:
    return pExisting->tPair.second;
}
