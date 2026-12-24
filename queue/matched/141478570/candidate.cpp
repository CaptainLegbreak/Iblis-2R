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
DamageAllocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the engine allocator seen through its vtable as a plain struct of function pointers

struct RBNode_1400A60F0;
void sub_00000001400A60F0(RBNode_1400A60F0** ppRoot, RBNode_1400A60F0* pNode);   // 0x00000001400A60F0

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_000000014005D040
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
};

// The node's key and value, built together: the key copied from the string asked for, the flag cleared.
struct Pair_141478570
{
    String_000000014005D040 tKey;           // 0x00
    bool bValue;                            // 0x28

    Pair_141478570(String_000000014005D040&& tFrom) : tKey(static_cast<String_000000014005D040&&>(tFrom)) { bValue = false; }
};

struct MapNode_141478570
{
    MapNode_141478570* pParent;             // 0x00
    MapNode_141478570* pLeft;               // 0x08
    MapNode_141478570* pRight;              // 0x10
    bool bBlack;                            // 0x18
    Pair_141478570 tPair;                   // 0x20
};

// Where the key goes: the parent, and the link to fill (null when the key is there; the parent is then its node).
struct Position_141478570
{
    MapNode_141478570* pParent;
    MapNode_141478570** ppSlot;
};

struct Map_141478570
{
    MapNode_141478570* pRoot;               // 0x00
    MapNode_141478570* pLeftmost;           // 0x08
    MapNode_141478570* pRightmost;          // 0x10
    U64 nUnknown18;
    U64 nCount;                             // 0x20

    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) Position_141478570 sub_0000000140753470(String_000000014005D040* pKey);   // 0x0000000140753470
    bool& sub_0000000141478570(String_000000014005D040* pKey);
};

// operator[]: the key's flag, inserting the key with a cleared flag when it is not there.
// 0x0000000141478570
bool& Map_141478570::sub_0000000141478570(String_000000014005D040* pKey)
{
    Position_141478570 tPosition = sub_0000000140753470(pKey);
    MapNode_141478570** ppSlot = tPosition.ppSlot;
    if (ppSlot)
    {
        DamageAllocator* pAllocator = sub_0000000140B3AC60();
        auto pfAlloc = pAllocator->pVTable->pfAlloc;
        MapNode_141478570* pNew = (MapNode_141478570*)pfAlloc(pAllocator, sizeof(MapNode_141478570), 0x10);
        pNew->tPair.Pair_141478570::Pair_141478570(static_cast<String_000000014005D040&&>(*pKey));
        MapNode_141478570* pParent = tPosition.pParent;
        ++nCount;
        pNew->pParent = pParent;
        pNew->pLeft = nullptr;
        pNew->pRight = nullptr;
        pNew->bBlack = false;
        if (pParent == (MapNode_141478570*)this)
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
        sub_00000001400A60F0((RBNode_1400A60F0**)this, (RBNode_1400A60F0*)pNew);
        return pNew->tPair.bValue;
    }
    return tPosition.pParent->tPair.bValue;
}
