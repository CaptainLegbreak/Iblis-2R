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

struct Text_1415075D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// An empty inner map.
struct InnerMap_1415075D0
{
    void* pRoot;                            // 0x00
    void* pLeftmost;                        // 0x08
    void* pRightmost;                       // 0x10
    bool b18;                               // 0x18
    U64 nCount;                             // 0x20

    InnerMap_1415075D0() : pRoot(nullptr), pLeftmost(this), pRightmost(this), b18(false), nCount(0) {}
};

// The mapped value: five cleared words, an empty inner map, and a cleared tail.
struct Value_1415075D0
{
    U64 n00 = 0;                            // 0x00
    U64 n08 = 0;                            // 0x08
    U64 n10 = 0;                            // 0x10
    U64 n18 = 0;                            // 0x18
    U64 n20 = 0;                            // 0x20
    InnerMap_1415075D0 tMap;                // 0x28
    U64 aTail[7];                           // 0x50
};

// The node's key and value, built together.
struct Key_1415075D0 : String_140035890
{
    Key_1415075D0(const Text_1415075D0& tText) { sub_000000014005CDA0(this, tText.pData, tText.nSize); }
};

struct Pair_1415075D0
{
    Key_1415075D0 tKey;                     // 0x00
    Value_1415075D0 tValue;                 // 0x28

    Pair_1415075D0(const Text_1415075D0& tText) : tKey(tText), tValue() {}
};

struct MapNode_1415075D0
{
    MapNode_1415075D0* pParent;             // 0x00
    MapNode_1415075D0* pLeft;               // 0x08
    MapNode_1415075D0* pRight;              // 0x10
    bool bBlack;                            // 0x18
    Pair_1415075D0 tPair;                   // 0x20
};

struct Map_1415075D0;
// Where the key goes: the parent, and the link to fill (null when the key is there; the parent is then its node).
struct Position_1415075D0
{
    MapNode_1415075D0* pParent;
    MapNode_1415075D0** ppSlot;
};

struct Registry_1407C4040
{
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) Position_1415075D0 FindInsertPos(const Text_1415075D0* pKey);   // 0x00000001407C4040
};

struct Map_1415075D0
{
    MapNode_1415075D0* pRoot;               // 0x00
    MapNode_1415075D0* pLeftmost;           // 0x08
    MapNode_1415075D0* pRightmost;          // 0x10
    U64 nUnknown18;
    U64 nCount;                             // 0x20

    Value_1415075D0& sub_00000001415075D0(const Text_1415075D0* pKey);
};

// operator[]: the key's value, inserting the key with a cleared value when it is not there.
// 0x00000001415075D0
Value_1415075D0& Map_1415075D0::sub_00000001415075D0(const Text_1415075D0* pKey)
{
    Position_1415075D0 tPosition = ((Registry_1407C4040*)this)->FindInsertPos(pKey);
    MapNode_1415075D0** ppSlot = tPosition.ppSlot;
    if (ppSlot)
    {
        DamageAllocator* pAllocator = sub_0000000140BB4BD0();
        auto pfAlloc = pAllocator->pVTable->pfAlloc;
        MapNode_1415075D0* pNew = (MapNode_1415075D0*)pfAlloc(pAllocator, sizeof(MapNode_1415075D0), 0x10);
        pNew->tPair.Pair_1415075D0::Pair_1415075D0(*pKey);
        MapNode_1415075D0* pParent = tPosition.pParent;
        ++nCount;
        pNew->pParent = pParent;
        pNew->pLeft = nullptr;
        pNew->pRight = nullptr;
        pNew->bBlack = false;
        if (pParent == (MapNode_1415075D0*)this)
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
