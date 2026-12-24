extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchange8, _InterlockedExchangeAdd)

struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockShared(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockShared(_RTL_SRWLOCK* SRWLock);

// The same path as the map's callers hold it, with the copy constructor the hasher's by-value argument is made with.
struct Payload_14025E210
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[0x9B];                         // 0x18

    Payload_14025E210(const Payload_14025E210& other);   // 0x00000001400F2880
};

struct Resource_1407DB7D0
{
    volatile long nRefs;                // 0x00
    volatile char nState;               // 0x04
    char pad05[0x1F];
    bool bDetached;                     // 0x24
};

struct Pair_1407E35F0
{
    Payload_14025E210 tKey;         // 0x00
    Resource_1407DB7D0* pValue;     // 0xB8
};

struct Node_1407E07F0
{
    Node_1407E07F0* pNext;          // 0x00
    Pair_1407E35F0 tPair;           // 0x08
};

unsigned long long sub_00000001404BA0A0(void* pHash, Payload_14025E210 tKey);   // 0x00000001404BA0A0

struct sub_00000001404CB310_Node
{
    sub_00000001404CB310_Node* pNext;   // 0x00
    void* pKey;                         // 0x08
};
sub_00000001404CB310_Node* sub_00000001404CB310(void* pThis, sub_00000001404CB310_Node* pHead, void** ppKey);   // 0x00000001404CB310

// The map's bucket count.
extern unsigned long long g_0000000141C1C440;   // 0x0000000141C1C440
// The map's buckets.
extern Node_1407E07F0** g_0000000141C1C448;   // 0x0000000141C1C448
extern char g_0000000141D5CC08[];   // 0x0000000141D5CC08
extern long g_0000000141D5BD1C;   // 0x0000000141D5BD1C

void sub_00000001407DBB70(void* pData);   // 0x00000001407DBB70
struct Request_1407E35F0
{
    int nType;                      // 0x00
};
void sub_00000001407DCDA0(Payload_14025E210* pPath, void* pArg, void* pResource);   // 0x00000001407DCDA0

struct Loader_1407E35F0
{
    void* p00;                      // 0x00
    Payload_14025E210 tPath;        // 0x08
};

// For a type-3 request hands the path to 0x1407DCDA0; otherwise finds the path's resource in the global path map
// (under the map's shared lock, holding a reference), marks it state 3, drops the live count when it was live, and
// releases the reference.
// 0x00000001407E35F0
void sub_00000001407E35F0(Loader_1407E35F0* pThis, void* pArg, const Request_1407E35F0* pRequest)
{
    Payload_14025E210* pPath = &pThis->tPath;
    if (pRequest->nType == 3)
    {
        sub_00000001407DCDA0(pPath, pArg, nullptr);
        return;
    }
    Resource_1407DB7D0* pResource = nullptr;
    AcquireSRWLockShared((_RTL_SRWLOCK*)g_0000000141D5CC08);
    if (g_0000000141C1C448)
    {
        unsigned long long nHash = sub_00000001404BA0A0(nullptr, *pPath);
        Node_1407E07F0** ppHead = &g_0000000141C1C448[nHash & (g_0000000141C1C440 - 1)];
        Node_1407E07F0* pNode = (Node_1407E07F0*)sub_00000001404CB310(nullptr, (sub_00000001404CB310_Node*)ppHead, (void**)pPath)->pNext;
        if (pNode)
        {
            pResource = pNode->tPair.pValue;
            if (pResource)
                _InterlockedExchangeAdd(&pResource->nRefs, 1);
        }
    }
    ReleaseSRWLockShared((_RTL_SRWLOCK*)g_0000000141D5CC08);
    if (pResource)
    {
        unsigned char nOld = _InterlockedExchange8(&pResource->nState, 3);
        if (!pResource->bDetached && nOld <= 1)
            _InterlockedExchangeAdd(&g_0000000141D5BD1C, -1);
        sub_00000001407DBB70(pResource);
    }
}
