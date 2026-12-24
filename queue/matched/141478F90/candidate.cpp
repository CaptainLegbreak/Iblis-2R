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

struct Text_141478F90
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// An empty inner map.
struct InnerMap_141478F90
{
    void* pRoot;                            // 0x00
    void* pLeftmost;                        // 0x08
    void* pRightmost;                       // 0x10
    bool b18;                               // 0x18
    U64 nCount;                             // 0x20

    InnerMap_141478F90() : pRoot(nullptr), pLeftmost(this), pRightmost(this), b18(false), nCount(0) {}
};

// The mapped value: five cleared words, an empty inner map, and a cleared tail.
struct Value_141478F90
{
    U64 n00 = 0;                            // 0x00
    U64 n08 = 0;                            // 0x08
    U64 n10 = 0;                            // 0x10
    U64 n18 = 0;                            // 0x18
    U64 n20 = 0;                            // 0x20
    InnerMap_141478F90 tMap;                // 0x28
    U64 aTail[7];                           // 0x50
};

// The node's key and value, built together.
struct Key_141478F90 : String_1400357E0
{
    Key_141478F90(const Text_141478F90& tText) { sub_000000014005CDB0(this, tText.pData, tText.nSize); }
};

struct Pair_141478F90
{
    Key_141478F90 tKey;                     // 0x00
    Value_141478F90 tValue;                 // 0x28

    Pair_141478F90(const Text_141478F90& tText) : tKey(tText), tValue() {}
};

struct MapNode_141478F90
{
    MapNode_141478F90* pParent;             // 0x00
    MapNode_141478F90* pLeft;               // 0x08
    MapNode_141478F90* pRight;              // 0x10
    bool bBlack;                            // 0x18
    Pair_141478F90 tPair;                   // 0x20
};

struct Map_141478F90;
// Where the key goes: the parent, and the link to fill (null when the key is there; the parent is then its node).
struct Position_141478F90
{
    MapNode_141478F90* pParent;
    MapNode_141478F90** ppSlot;
};

struct Registry_140753470
{
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) Position_141478F90 FindInsertPos(const Text_141478F90* pKey);   // 0x0000000140753470
};

struct Map_141478F90
{
    MapNode_141478F90* pRoot;               // 0x00
    MapNode_141478F90* pLeftmost;           // 0x08
    MapNode_141478F90* pRightmost;          // 0x10
    U64 nUnknown18;
    U64 nCount;                             // 0x20

    Value_141478F90& sub_0000000141478F90(const Text_141478F90* pKey);
};

// operator[]: the key's value, inserting the key with a cleared value when it is not there.
// 0x0000000141478F90
Value_141478F90& Map_141478F90::sub_0000000141478F90(const Text_141478F90* pKey)
{
    Position_141478F90 tPosition = ((Registry_140753470*)this)->FindInsertPos(pKey);
    MapNode_141478F90** ppSlot = tPosition.ppSlot;
    if (ppSlot)
    {
        DamageAllocator* pAllocator = sub_0000000140B3AC60();
        auto pfAlloc = pAllocator->pVTable->pfAlloc;
        MapNode_141478F90* pNew = (MapNode_141478F90*)pfAlloc(pAllocator, sizeof(MapNode_141478F90), 0x10);
        pNew->tPair.Pair_141478F90::Pair_141478F90(*pKey);
        MapNode_141478F90* pParent = tPosition.pParent;
        ++nCount;
        pNew->pParent = pParent;
        pNew->pLeft = nullptr;
        pNew->pRight = nullptr;
        pNew->bBlack = false;
        if (pParent == (MapNode_141478F90*)this)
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
