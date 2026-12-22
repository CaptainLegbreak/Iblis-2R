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

struct String_000000014005D060
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
};

// The node's key and value, built together: the key copied from the string asked for, the flag cleared.
struct Pair_141506BB0
{
    String_000000014005D060 tKey;           // 0x00
    bool bValue;                            // 0x28

    Pair_141506BB0(String_000000014005D060&& tFrom) : tKey(static_cast<String_000000014005D060&&>(tFrom)) { bValue = false; }
};

struct MapNode_141506BB0
{
    MapNode_141506BB0* pParent;             // 0x00
    MapNode_141506BB0* pLeft;               // 0x08
    MapNode_141506BB0* pRight;              // 0x10
    bool bBlack;                            // 0x18
    Pair_141506BB0 tPair;                   // 0x20
};

// Where the key goes: the parent, and the link to fill (null when the key is there; the parent is then its node).
struct Position_141506BB0
{
    MapNode_141506BB0* pParent;
    MapNode_141506BB0** ppSlot;
};

struct Map_141506BB0
{
    MapNode_141506BB0* pRoot;               // 0x00
    MapNode_141506BB0* pLeftmost;           // 0x08
    MapNode_141506BB0* pRightmost;          // 0x10
    U64 nUnknown18;
    U64 nCount;                             // 0x20

    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) Position_141506BB0 sub_00000001407C4040(String_000000014005D060* pKey);   // 0x00000001407C4040
    bool& sub_0000000141506BB0(String_000000014005D060* pKey);
};

// operator[]: the key's flag, inserting the key with a cleared flag when it is not there.
// 0x0000000141506BB0
bool& Map_141506BB0::sub_0000000141506BB0(String_000000014005D060* pKey)
{
    Position_141506BB0 tPosition = sub_00000001407C4040(pKey);
    MapNode_141506BB0** ppSlot = tPosition.ppSlot;
    if (ppSlot)
    {
        DamageAllocator* pAllocator = sub_0000000140BB4BD0();
        auto pfAlloc = pAllocator->pVTable->pfAlloc;
        MapNode_141506BB0* pNew = (MapNode_141506BB0*)pfAlloc(pAllocator, sizeof(MapNode_141506BB0), 0x10);
        pNew->tPair.Pair_141506BB0::Pair_141506BB0(static_cast<String_000000014005D060&&>(*pKey));
        MapNode_141506BB0* pParent = tPosition.pParent;
        ++nCount;
        pNew->pParent = pParent;
        pNew->pLeft = nullptr;
        pNew->pRight = nullptr;
        pNew->bBlack = false;
        if (pParent == (MapNode_141506BB0*)this)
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
        return pNew->tPair.bValue;
    }
    return tPosition.pParent->tPair.bValue;
}
