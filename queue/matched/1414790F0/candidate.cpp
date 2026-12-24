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

struct Text_1414790F0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// An empty inner map, the mapped value.
struct InnerMap_1414790F0
{
    void* pRoot;                            // 0x00
    void* pLeftmost;                        // 0x08
    void* pRightmost;                       // 0x10
    bool b18;                               // 0x18
    U64 nCount;                             // 0x20

    InnerMap_1414790F0() : pRoot(nullptr), pLeftmost(this), pRightmost(this), b18(false), nCount(0) {}
};

// The node's key and value, built together.
struct Key_1414790F0 : String_1400357E0
{
    Key_1414790F0(const Text_1414790F0& tText) { sub_000000014005CDB0(this, tText.pData, tText.nSize); }
};

struct Pair_1414790F0
{
    Key_1414790F0 tKey;                     // 0x00
    InnerMap_1414790F0 tValue;              // 0x28

    Pair_1414790F0(const Text_1414790F0& tText) : tKey(tText) {}
};

struct MapNode_1414790F0
{
    MapNode_1414790F0* pParent;             // 0x00
    MapNode_1414790F0* pLeft;               // 0x08
    MapNode_1414790F0* pRight;              // 0x10
    bool bBlack;                            // 0x18
    Pair_1414790F0 tPair;                   // 0x20
};

struct Map_1414790F0;
// Where the key goes: the parent, and the link to fill (null when the key is there; the parent is then its node).
struct Position_1414790F0
{
    MapNode_1414790F0* pParent;
    MapNode_1414790F0** ppSlot;
};

struct Map_1414790F0
{
    MapNode_1414790F0* pRoot;               // 0x00
    MapNode_1414790F0* pLeftmost;           // 0x08
    MapNode_1414790F0* pRightmost;          // 0x10
    U64 nUnknown18;
    U64 nCount;                             // 0x20

    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) Position_1414790F0 sub_0000000140753470(const Text_1414790F0* pKey);   // 0x0000000140753470
    InnerMap_1414790F0& sub_00000001414790F0(const Text_1414790F0* pKey);
};

// operator[]: the key's value, inserting the key with an empty inner map when it is not there.
// 0x00000001414790F0
InnerMap_1414790F0& Map_1414790F0::sub_00000001414790F0(const Text_1414790F0* pKey)
{
    Position_1414790F0 tPosition = sub_0000000140753470(pKey);
    MapNode_1414790F0** ppSlot = tPosition.ppSlot;
    if (ppSlot)
    {
        DamageAllocator* pAllocator = sub_0000000140B3AC60();
        auto pfAlloc = pAllocator->pVTable->pfAlloc;
        MapNode_1414790F0* pNew = (MapNode_1414790F0*)pfAlloc(pAllocator, sizeof(MapNode_1414790F0), 0x10);
        pNew->tPair.Pair_1414790F0::Pair_1414790F0(*pKey);
        MapNode_1414790F0* pParent = tPosition.pParent;
        ++nCount;
        pNew->pParent = pParent;
        pNew->pLeft = nullptr;
        pNew->pRight = nullptr;
        pNew->bBlack = false;
        if (pParent == (MapNode_1414790F0*)this)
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
        return pNew->tPair.tValue;
    }
    return tPosition.pParent->tPair.tValue;
}
