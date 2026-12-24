// iblis: std:c++17
#include <new>

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A path with a 0x9A-character buffer of its own; the capacity's top bit marks that buffer.
struct String_14025D300
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                         // 0x18

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
};

// The same path as the map's callers hold it, with the copy constructor the hasher's by-value argument is made with.
struct Payload_14025E210
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[0x9B];                         // 0x18

    Payload_14025E210(const Payload_14025E210& other);   // 0x00000001400F2880
};

// A shared pointer: the object and its control block.
struct SharedPtr_14054C350
{
    void* pObject;                  // 0x00
    void* pControl;                 // 0x08

    SharedPtr_14054C350() : pObject(nullptr), pControl(nullptr) {}
};

struct Pair_14054C350
{
    String_14025D300 tKey;          // 0x00
    SharedPtr_14054C350 tValue;     // 0xB8

    Pair_14054C350(String_14025D300&& tKeyIn) : tKey((String_14025D300&&)tKeyIn), tValue() {}
};

struct Node_14054C350
{
    Node_14054C350* pNext;          // 0x00
    Pair_14054C350 tPair;           // 0x08
};

unsigned long long sub_00000001404BA0A0(void* pHash, Payload_14025E210 tKey);   // 0x00000001404BA0A0

struct sub_00000001404CB310_Node
{
    sub_00000001404CB310_Node* pNext;   // 0x00
    void* pKey;                         // 0x08
};
sub_00000001404CB310_Node* sub_00000001404CB310(void* pThis, sub_00000001404CB310_Node* pHead, void** ppKey);   // 0x00000001404CB310

struct BlzHashTable;
void sub_000000014054D670(BlzHashTable* pMap, unsigned long long nBuckets);   // 0x000000014054D670

// The map's bucket count.
extern unsigned long long g_0000000141AD0BB0;   // 0x0000000141AD0BB0
// The map's buckets.
extern Node_14054C350** g_0000000141AD0BB8;   // 0x0000000141AD0BB8
// The map's node count.
extern unsigned long long g_0000000141AD0BC0;   // 0x0000000141AD0BC0
// The map's largest load factor.
extern float g_0000000141AD0BC8;   // 0x0000000141AD0BC8

// Finds a path's shared pointer in the global path map, adding an empty one when the path is new. The map, the hasher and
// the comparer are arguments nothing reads: link-time code generation dropped them.
// 0x000000014054C350
SharedPtr_14054C350* sub_000000014054C350(void* pMap, Payload_14025E210& tKey)
{
    if (!g_0000000141AD0BB8)
        sub_000000014054D670(nullptr, g_0000000141AD0BB0);
    unsigned long long nHash = sub_00000001404BA0A0(nullptr, tKey);
    Node_14054C350** ppHead = &g_0000000141AD0BB8[nHash & (g_0000000141AD0BB0 - 1)];
    Node_14054C350* pNode = (Node_14054C350*)sub_00000001404CB310(nullptr, (sub_00000001404CB310_Node*)ppHead, (void**)&tKey)->pNext;
    if (!pNode)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Node_14054C350* pNew = (Node_14054C350*)pfnAllocate(pAllocator, sizeof(Node_14054C350), 16);
        
        new (&pNew->tPair) Pair_14054C350((String_14025D300&&)tKey);
        *ppHead = pNew;
        ++g_0000000141AD0BC0;
        unsigned long long nBuckets = g_0000000141AD0BB0;
        if ((float)g_0000000141AD0BC0 / (float)nBuckets > g_0000000141AD0BC8)
            sub_000000014054D670(nullptr, nBuckets * 2);
        return &pNew->tPair.tValue;
    }
    return &pNode->tPair.tValue;
}
