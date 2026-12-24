// iblis: std:c++17
#include <new>

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A path with a 0x9A-character buffer of its own; the capacity's top bit marks that buffer.
struct String_1402A5050
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                         // 0x18

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
};

// The same path as the map's callers hold it, with the copy constructor the hasher's by-value argument is made with.
struct Payload_1402A5F60
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[0x9B];                         // 0x18

    Payload_1402A5F60(const Payload_1402A5F60& other);   // 0x0000000140111C30
};

// A shared pointer: the object and its control block.
struct SharedPtr_1405BAE20
{
    void* pObject;                  // 0x00
    void* pControl;                 // 0x08

    SharedPtr_1405BAE20() : pObject(nullptr), pControl(nullptr) {}
};

struct Pair_1405BAE20
{
    String_1402A5050 tKey;          // 0x00
    SharedPtr_1405BAE20 tValue;     // 0xB8

    Pair_1405BAE20(String_1402A5050&& tKeyIn) : tKey((String_1402A5050&&)tKeyIn), tValue() {}
};

struct Node_1405BAE20
{
    Node_1405BAE20* pNext;          // 0x00
    Pair_1405BAE20 tPair;           // 0x08
};

unsigned long long sub_0000000140528980(void* pHash, Payload_1402A5F60 tKey);   // 0x0000000140528980

struct sub_0000000140539BB0_Node
{
    sub_0000000140539BB0_Node* pNext;   // 0x00
    void* pKey;                         // 0x08
};
sub_0000000140539BB0_Node* sub_0000000140539BB0(void* pThis, sub_0000000140539BB0_Node* pHead, void** ppKey);   // 0x0000000140539BB0

struct BlzHashTable;
void sub_00000001405BC140(BlzHashTable* pMap, unsigned long long nBuckets);   // 0x00000001405BC140

// The map's bucket count.
extern unsigned long long g_0000000141BBFD98;   // 0x0000000141BBFD98
// The map's buckets.
extern Node_1405BAE20** g_0000000141BBFDA0;   // 0x0000000141BBFDA0
// The map's node count.
extern unsigned long long g_0000000141BBFDA8;   // 0x0000000141BBFDA8
// The map's largest load factor.
extern float g_0000000141BBFDB0;   // 0x0000000141BBFDB0

// Finds a path's shared pointer in the global path map, adding an empty one when the path is new. The map, the hasher and
// the comparer are arguments nothing reads: link-time code generation dropped them.
// 0x00000001405BAE20
SharedPtr_1405BAE20* sub_00000001405BAE20(void* pMap, Payload_1402A5F60& tKey)
{
    if (!g_0000000141BBFDA0)
        sub_00000001405BC140(nullptr, g_0000000141BBFD98);
    unsigned long long nHash = sub_0000000140528980(nullptr, tKey);
    Node_1405BAE20** ppHead = &g_0000000141BBFDA0[nHash & (g_0000000141BBFD98 - 1)];
    Node_1405BAE20* pNode = (Node_1405BAE20*)sub_0000000140539BB0(nullptr, (sub_0000000140539BB0_Node*)ppHead, (void**)&tKey)->pNext;
    if (!pNode)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Node_1405BAE20* pNew = (Node_1405BAE20*)pfnAllocate(pAllocator, sizeof(Node_1405BAE20), 16);
        
        new (&pNew->tPair) Pair_1405BAE20((String_1402A5050&&)tKey);
        *ppHead = pNew;
        ++g_0000000141BBFDA8;
        unsigned long long nBuckets = g_0000000141BBFD98;
        if ((float)g_0000000141BBFDA8 / (float)nBuckets > g_0000000141BBFDB0)
            sub_00000001405BC140(nullptr, nBuckets * 2);
        return &pNew->tPair.tValue;
    }
    return &pNode->tPair.tValue;
}
