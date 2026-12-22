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
DamageAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the engine allocator seen through its vtable as a plain struct of function pointers

struct RBNode_1400BD060;
void sub_00000001400BD060(RBNode_1400BD060** ppRoot, RBNode_1400BD060* pNode);   // 0x00000001400BD060

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Text_141507730
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// An empty inner map, the mapped value.
struct InnerMap_141507730
{
    void* pRoot;                            // 0x00
    void* pLeftmost;                        // 0x08
    void* pRightmost;                       // 0x10
    bool b18;                               // 0x18
    U64 nCount;                             // 0x20

    InnerMap_141507730() : pRoot(nullptr), pLeftmost(this), pRightmost(this), b18(false), nCount(0) {}
};

// The node's key and value, built together.
struct Key_141507730 : String_140035890
{
    Key_141507730(const Text_141507730& tText) { sub_000000014005CDA0(this, tText.pData, tText.nSize); }
};

struct Pair_141507730
{
    Key_141507730 tKey;                     // 0x00
    InnerMap_141507730 tValue;              // 0x28

    Pair_141507730(const Text_141507730& tText) : tKey(tText) {}
};

struct MapNode_141507730
{
    MapNode_141507730* pParent;             // 0x00
    MapNode_141507730* pLeft;               // 0x08
    MapNode_141507730* pRight;              // 0x10
    bool bBlack;                            // 0x18
    Pair_141507730 tPair;                   // 0x20
};

struct Map_141507730;
// Where the key goes: the parent, and the link to fill (null when the key is there; the parent is then its node).
struct Position_141507730
{
    MapNode_141507730* pParent;
    MapNode_141507730** ppSlot;
};

struct Map_141507730
{
    MapNode_141507730* pRoot;               // 0x00
    MapNode_141507730* pLeftmost;           // 0x08
    MapNode_141507730* pRightmost;          // 0x10
    U64 nUnknown18;
    U64 nCount;                             // 0x20

    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) Position_141507730 sub_00000001407C4040(const Text_141507730* pKey);   // 0x00000001407C4040
    InnerMap_141507730& sub_0000000141507730(const Text_141507730* pKey);
};

// operator[]: the key's value, inserting the key with an empty inner map when it is not there.
// 0x0000000141507730
InnerMap_141507730& Map_141507730::sub_0000000141507730(const Text_141507730* pKey)
{
    Position_141507730 tPosition = sub_00000001407C4040(pKey);
    MapNode_141507730** ppSlot = tPosition.ppSlot;
    if (ppSlot)
    {
        DamageAllocator* pAllocator = sub_0000000140BB4BD0();
        auto pfAlloc = pAllocator->pVTable->pfAlloc;
        MapNode_141507730* pNew = (MapNode_141507730*)pfAlloc(pAllocator, sizeof(MapNode_141507730), 0x10);
        pNew->tPair.Pair_141507730::Pair_141507730(*pKey);
        MapNode_141507730* pParent = tPosition.pParent;
        ++nCount;
        pNew->pParent = pParent;
        pNew->pLeft = nullptr;
        pNew->pRight = nullptr;
        pNew->bBlack = false;
        if (pParent == (MapNode_141507730*)this)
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
        return pNew->tPair.tValue;
    }
    return tPosition.pParent->tPair.tValue;
}
