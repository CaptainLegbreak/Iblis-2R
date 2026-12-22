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
struct Payload_1402A5F60
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[0x9B];                         // 0x18

    Payload_1402A5F60(const Payload_1402A5F60& other);   // 0x0000000140111C30
};

struct Resource_14084C910
{
    volatile long nRefs;                // 0x00
    volatile char nState;               // 0x04
    char pad05[0x1F];
    bool bDetached;                     // 0x24
};

struct Pair_1408547A0
{
    Payload_1402A5F60 tKey;         // 0x00
    Resource_14084C910* pValue;     // 0xB8
};

struct Node_1408519A0
{
    Node_1408519A0* pNext;          // 0x00
    Pair_1408547A0 tPair;           // 0x08
};

unsigned long long sub_0000000140528980(void* pHash, Payload_1402A5F60 tKey);   // 0x0000000140528980

struct sub_0000000140539BB0_Node
{
    sub_0000000140539BB0_Node* pNext;   // 0x00
    void* pKey;                         // 0x08
};
sub_0000000140539BB0_Node* sub_0000000140539BB0(void* pThis, sub_0000000140539BB0_Node* pHead, void** ppKey);   // 0x0000000140539BB0

// The map's bucket count.
extern unsigned long long g_0000000141D0B610;   // 0x0000000141D0B610
// The map's buckets.
extern Node_1408519A0** g_0000000141D0B618;   // 0x0000000141D0B618
extern char g_0000000141E4BEB8[];   // 0x0000000141E4BEB8
extern long g_0000000141E4AFCC;   // 0x0000000141E4AFCC

void sub_000000014084CCB0(void* pData);   // 0x000000014084CCB0
struct Request_1408547A0
{
    int nType;                      // 0x00
};
void sub_000000014084DEE0(Payload_1402A5F60* pPath, void* pArg, void* pResource);   // 0x000000014084DEE0

struct Loader_1408547A0
{
    void* p00;                      // 0x00
    Payload_1402A5F60 tPath;        // 0x08
};

// For a type-3 request hands the path to 0x14084DEE0; otherwise finds the path's resource in the global path map
// (under the map's shared lock, holding a reference), marks it state 3, drops the live count when it was live, and
// releases the reference.
// 0x00000001408547A0
void sub_00000001408547A0(Loader_1408547A0* pThis, void* pArg, const Request_1408547A0* pRequest)
{
    Payload_1402A5F60* pPath = &pThis->tPath;
    if (pRequest->nType == 3)
    {
        sub_000000014084DEE0(pPath, pArg, nullptr);
        return;
    }
    Resource_14084C910* pResource = nullptr;
    AcquireSRWLockShared((_RTL_SRWLOCK*)g_0000000141E4BEB8);
    if (g_0000000141D0B618)
    {
        unsigned long long nHash = sub_0000000140528980(nullptr, *pPath);
        Node_1408519A0** ppHead = &g_0000000141D0B618[nHash & (g_0000000141D0B610 - 1)];
        Node_1408519A0* pNode = (Node_1408519A0*)sub_0000000140539BB0(nullptr, (sub_0000000140539BB0_Node*)ppHead, (void**)pPath)->pNext;
        if (pNode)
        {
            pResource = pNode->tPair.pValue;
            if (pResource)
                _InterlockedExchangeAdd(&pResource->nRefs, 1);
        }
    }
    ReleaseSRWLockShared((_RTL_SRWLOCK*)g_0000000141E4BEB8);
    if (pResource)
    {
        unsigned char nOld = _InterlockedExchange8(&pResource->nState, 3);
        if (!pResource->bDetached && nOld <= 1)
            _InterlockedExchangeAdd(&g_0000000141E4AFCC, -1);
        sub_000000014084CCB0(pResource);
    }
}
