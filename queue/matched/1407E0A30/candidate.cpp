// iblis: std:c++17
#include <new>

struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);

struct Control_140B431C0;
void sub_0000000140B437E0(Control_140B431C0* pControl, void* p);   // 0x0000000140B437E0
void* sub_0000000140B43680(Control_140B431C0* pControl, unsigned long long nAlign, unsigned long long nSize);   // 0x0000000140B43680
struct Registry_1405DB530;
extern Registry_1405DB530* g_0000000141C1C410;   // 0x0000000141C1C410
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern _RTL_SRWLOCK g_0000000141C1C418;   // 0x0000000141C1C418

// A path with a 0x9A-character buffer of its own; the capacity's top bit marks that buffer.
struct Payload_14025E210
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[0x9B];                         // 0x18

    Payload_14025E210(const Payload_14025E210& other);   // 0x00000001400F2880
    ~Payload_14025E210()
    {
        if ((long long)nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Pair_1407E0910
{
    Payload_14025E210 tKey;         // 0x00
    void* pValue;                   // 0xB8

    Pair_1407E0910(const Payload_14025E210& tKeyIn) : tKey(tKeyIn), pValue(nullptr) {}
};

struct Node_1407E07F0
{
    Node_1407E07F0* pNext;          // 0x00
    Pair_1407E0910 tPair;           // 0x08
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


// Removes a path from the global path map; returns how many were removed (0 or 1). The map and hasher arguments are dropped by
// link-time code generation, as in 0x1407E0910.
// 0x00000001407E0A30
unsigned long long sub_00000001407E0A30(void* pMap, const Payload_14025E210& tKey)
{
    if (!g_0000000141C1C448)
        return 0;
    unsigned long long nHash = sub_00000001404BA0A0(nullptr, tKey);
    Node_1407E07F0** ppLink = (Node_1407E07F0**)sub_00000001404CB310(nullptr, (sub_00000001404CB310_Node*)&g_0000000141C1C448[nHash & (g_0000000141C1C440 - 1)], (void**)&tKey);
    Node_1407E07F0* pNode = *ppLink;
    if (!pNode)
        return 0;
    Node_1407E07F0* pNext = pNode->pNext;
    pNode->tPair.~Pair_1407E0910();
    AcquireSRWLockExclusive(&g_0000000141C1C418);
    sub_0000000140B437E0((Control_140B431C0*)g_0000000141C1C410, pNode);
    ReleaseSRWLockExclusive(&g_0000000141C1C418);
    *ppLink = pNext;
    --g_0000000141C1C450;
    return 1;
}
