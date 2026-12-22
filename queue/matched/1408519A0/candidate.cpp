// iblis: std:c++17
#include <new>

struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);

struct Control_140BBD210;
void* sub_0000000140BBD990(Control_140BBD210* pControl, unsigned long long nAlign, unsigned long long nSize);   // 0x0000000140BBD990
struct Registry_14064ACE0;
extern Registry_14064ACE0* g_0000000141D0B5E0;   // 0x0000000141D0B5E0
extern char g_0000000141D0B5E8[];   // 0x0000000141D0B5E8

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

struct Pair_1408519A0
{
    String_1402A5050 tKey;          // 0x00
    void* pValue;                   // 0xB8

    Pair_1408519A0(String_1402A5050&& tKeyIn) : tKey((String_1402A5050&&)tKeyIn), pValue(nullptr) {}
};

struct Node_1408519A0
{
    Node_1408519A0* pNext;          // 0x00
    Pair_1408519A0 tPair;           // 0x08
};

unsigned long long sub_0000000140528980(void* pHash, Payload_1402A5F60 tKey);   // 0x0000000140528980

struct sub_0000000140539BB0_Node
{
    sub_0000000140539BB0_Node* pNext;   // 0x00
    void* pKey;                         // 0x08
};
sub_0000000140539BB0_Node* sub_0000000140539BB0(void* pThis, sub_0000000140539BB0_Node* pHead, void** ppKey);   // 0x0000000140539BB0

struct BlzHashTable;
bool sub_0000000140852360();   // 0x0000000140852360
void sub_00000001408523E0(BlzHashTable* pMap, unsigned long long nBuckets);   // 0x00000001408523E0

// The map's bucket count.
extern unsigned long long g_0000000141D0B610;   // 0x0000000141D0B610
// The map's buckets.
extern Node_1408519A0** g_0000000141D0B618;   // 0x0000000141D0B618
// The map's node count.
extern unsigned long long g_0000000141D0B620;   // 0x0000000141D0B620

inline void* Allocate_1408519A0(unsigned long long nSize, unsigned long long nAlign)
{
    AcquireSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141D0B5E8);
    void* pMemory = sub_0000000140BBD990((Control_140BBD210*)g_0000000141D0B5E0, nAlign, nSize);
    ReleaseSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141D0B5E8);
    return pMemory;
}

// Finds a path's value in the global path map, adding an empty one when the path is new. The map, the hasher and the
// comparer are arguments nothing reads: link-time code generation dropped them.
// 0x00000001408519A0
void** sub_00000001408519A0(void* pMap, Payload_1402A5F60& tKey)
{
    if (!g_0000000141D0B618)
        sub_00000001408523E0(nullptr, g_0000000141D0B610);
    unsigned long long nHash = sub_0000000140528980(nullptr, tKey);
    Node_1408519A0** ppHead = &g_0000000141D0B618[nHash & (g_0000000141D0B610 - 1)];
    Node_1408519A0* pNode = (Node_1408519A0*)sub_0000000140539BB0(nullptr, (sub_0000000140539BB0_Node*)ppHead, (void**)&tKey)->pNext;
    if (!pNode)
    {
        Node_1408519A0* pNew = (Node_1408519A0*)Allocate_1408519A0(sizeof(Node_1408519A0), 8);
        pNew->pNext = *ppHead;
        new (&pNew->tPair) Pair_1408519A0((String_1402A5050&&)tKey);
        *ppHead = pNew;
        ++g_0000000141D0B620;
        sub_0000000140852360();
        return &pNew->tPair.pValue;
    }
    return &pNode->tPair.pValue;
}
