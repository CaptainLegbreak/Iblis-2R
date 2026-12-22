// iblis: std:c++17
#include <new>

struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);

struct Control_140BBD210;
void sub_0000000140BBDAF0(Control_140BBD210* pControl, void* p);   // 0x0000000140BBDAF0
void* sub_0000000140BBD990(Control_140BBD210* pControl, unsigned long long nAlign, unsigned long long nSize);   // 0x0000000140BBD990
struct Registry_14064ACE0;
extern Registry_14064ACE0* g_0000000141D0B5E0;   // 0x0000000141D0B5E0
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern char g_0000000141D0B5E8[];   // 0x0000000141D0B5E8

// A path with a 0x9A-character buffer of its own; the capacity's top bit marks that buffer.
struct Payload_1402A5F60
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[0x9B];                         // 0x18

    Payload_1402A5F60(const Payload_1402A5F60& other);   // 0x0000000140111C30
    ~Payload_1402A5F60()
    {
        if ((long long)nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Pair_140851AC0
{
    Payload_1402A5F60 tKey;         // 0x00
    void* pValue;                   // 0xB8

    Pair_140851AC0(const Payload_1402A5F60& tKeyIn) : tKey(tKeyIn), pValue(nullptr) {}
};

struct Node_140851AC0
{
    Node_140851AC0* pNext;          // 0x00
    Pair_140851AC0 tPair;           // 0x08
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
extern Node_140851AC0** g_0000000141D0B618;   // 0x0000000141D0B618
// iblis: differs the buckets hold this unit's node type (as in 0x140851AC0)
// The map's node count.
extern unsigned long long g_0000000141D0B620;   // 0x0000000141D0B620


// Removes a path from the global path map; returns how many were removed (0 or 1). The map and hasher arguments are dropped by
// link-time code generation, as in 0x140851AC0.
// 0x0000000140851BE0
unsigned long long sub_0000000140851BE0(void* pMap, const Payload_1402A5F60& tKey)
{
    if (!g_0000000141D0B618)
        return 0;
    unsigned long long nHash = sub_0000000140528980(nullptr, tKey);
    Node_140851AC0** ppLink = (Node_140851AC0**)sub_0000000140539BB0(nullptr, (sub_0000000140539BB0_Node*)&g_0000000141D0B618[nHash & (g_0000000141D0B610 - 1)], (void**)&tKey);
    Node_140851AC0* pNode = *ppLink;
    if (!pNode)
        return 0;
    Node_140851AC0* pNext = pNode->pNext;
    pNode->tPair.~Pair_140851AC0();
    AcquireSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141D0B5E8);
    sub_0000000140BBDAF0((Control_140BBD210*)g_0000000141D0B5E0, pNode);
    ReleaseSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141D0B5E8);
    *ppLink = pNext;
    --g_0000000141D0B620;
    return 1;
}
