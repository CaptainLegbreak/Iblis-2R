#include <intrin.h>
#include "D2R/BlzString.h"

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
extern const char g_0000000141808828[];   // 0x0000000141808828

// The error the request would report (built and dropped here).
struct RpcError_140C73F90
{
    const void* volatile pVtbl;             // 0x00
    String_140035890 tMessage;              // 0x08
    unsigned long long n30;                 // 0x30

    RpcError_140C73F90() : pVtbl(g_0000000141808828) { n30 = 0; }
    ~RpcError_140C73F90() { pVtbl = g_0000000141808828; }
};

struct RpcResult_140C73F90
{
    char pad00[0x10];
    unsigned long long nError;              // 0x10
    const char* pMessage;                   // 0x18
};

struct Request_140C73F90
{
    char pad00[0x40];
    RpcResult_140C73F90* pResult;           // 0x40
    char pad48[0x18];
    bool bDone;                             // 0x60
};

struct RpcStatus_140C73F90
{
    unsigned int nFirst;                    // 0x00
    unsigned int nSecond;                   // 0x04
};

struct Owner_140C73F90;

// A shared object's reference counts (MSVC's _Ref_count_base layout).
struct RefCount_140C73F90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

// Answers the "create characters" request with the RPC status, while its owner is alive.
struct Handler_140C73F90
{
    void* pVtbl;                            // 0x00
    Owner_140C73F90* pOwner;                // 0x08
    RefCount_140C73F90* pRef;               // 0x10
    Request_140C73F90* pRequest;            // 0x18

    void OnResult(const RpcStatus_140C73F90& tStatusIn);
};

// 0x0000000140C73F90
void Handler_140C73F90::OnResult(const RpcStatus_140C73F90& tStatusIn)
{
    RpcStatus_140C73F90 tStatus = tStatusIn;
    RefCount_140C73F90* pCount = pRef;
    if (!pCount)
        return;
    for (;;)
    {
        long nUses = pCount->nUses;
        if (!nUses)
            return;
        if (_InterlockedCompareExchange(&pCount->nUses, nUses + 1, nUses) == nUses)
            break;
    }
    Owner_140C73F90* pAlive = pOwner;
    if (_InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
    {
        pCount->Destroy();
        if (_InterlockedDecrement(&pCount->nWeaks) == 0)
            pCount->DeleteThis();
    }
    if (!pAlive)
        return;
    if (tStatus.nFirst == 0 && tStatus.nSecond == 0)
    {
        Request_140C73F90* pReq = pRequest;
        pReq->pResult->nError = 0;
        pReq->pResult->pMessage = g_00000001415F6C40;
        pReq->bDone = true;
    }
    else
    {
        Request_140C73F90* pReq = pRequest;
        RpcError_140C73F90 tError;
        pReq->pResult->nError = ((unsigned long long)tStatus.nFirst << 32) | tStatus.nSecond;
        pReq->pResult->pMessage = "[INTERNAL] CreateCharactersFromTemplatesResponse - RPC error";
        pReq->bDone = true;
    }
}
