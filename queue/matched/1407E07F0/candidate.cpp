// iblis: std:c++17
#include <new>

struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);

struct Control_140B431C0;
void* sub_0000000140B43680(Control_140B431C0* pControl, unsigned long long nAlign, unsigned long long nSize);   // 0x0000000140B43680
struct Registry_1405DB530;
extern Registry_1405DB530* g_0000000141C1C410;   // 0x0000000141C1C410
extern _RTL_SRWLOCK g_0000000141C1C418;   // 0x0000000141C1C418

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

struct Pair_1407E07F0
{
    String_14025D300 tKey;          // 0x00
    void* pValue;                   // 0xB8

    Pair_1407E07F0(String_14025D300&& tKeyIn) : tKey((String_14025D300&&)tKeyIn), pValue(nullptr) {}
};

struct Node_1407E07F0
{
    Node_1407E07F0* pNext;          // 0x00
    Pair_1407E07F0 tPair;           // 0x08
};

unsigned long long sub_00000001404BA0A0(void* pHash, Payload_14025E210 tKey);   // 0x00000001404BA0A0

struct sub_00000001404CB310_Node
{
    sub_00000001404CB310_Node* pNext;   // 0x00
    void* pKey;                         // 0x08
};
sub_00000001404CB310_Node* sub_00000001404CB310(void* pThis, sub_00000001404CB310_Node* pHead, void** ppKey);   // 0x00000001404CB310

struct BlzHashTable;
bool sub_00000001407E11B0();   // 0x00000001407E11B0
void sub_00000001407E1230(BlzHashTable* pMap, unsigned long long nBuckets);   // 0x00000001407E1230

// The map's bucket count.
extern unsigned long long g_0000000141C1C440;   // 0x0000000141C1C440
// The map's buckets.
extern Node_1407E07F0** g_0000000141C1C448;   // 0x0000000141C1C448
// The map's node count.
extern unsigned long long g_0000000141C1C450;   // 0x0000000141C1C450

inline void* Allocate_1407E07F0(unsigned long long nSize, unsigned long long nAlign)
{
    AcquireSRWLockExclusive(&g_0000000141C1C418);
    void* pMemory = sub_0000000140B43680((Control_140B431C0*)g_0000000141C1C410, nAlign, nSize);
    ReleaseSRWLockExclusive(&g_0000000141C1C418);
    return pMemory;
}

// Finds a path's value in the global path map, adding an empty one when the path is new. The map, the hasher and the
// comparer are arguments nothing reads: link-time code generation dropped them.
// 0x00000001407E07F0
void** sub_00000001407E07F0(void* pMap, Payload_14025E210& tKey)
{
    if (!g_0000000141C1C448)
        sub_00000001407E1230(nullptr, g_0000000141C1C440);
    unsigned long long nHash = sub_00000001404BA0A0(nullptr, tKey);
    Node_1407E07F0** ppHead = &g_0000000141C1C448[nHash & (g_0000000141C1C440 - 1)];
    Node_1407E07F0* pNode = (Node_1407E07F0*)sub_00000001404CB310(nullptr, (sub_00000001404CB310_Node*)ppHead, (void**)&tKey)->pNext;
    if (!pNode)
    {
        Node_1407E07F0* pNew = (Node_1407E07F0*)Allocate_1407E07F0(sizeof(Node_1407E07F0), 8);
        pNew->pNext = *ppHead;
        new (&pNew->tPair) Pair_1407E07F0((String_14025D300&&)tKey);
        *ppHead = pNew;
        ++g_0000000141C1C450;
        sub_00000001407E11B0();
        return &pNew->tPair.pValue;
    }
    return &pNode->tPair.pValue;
}
