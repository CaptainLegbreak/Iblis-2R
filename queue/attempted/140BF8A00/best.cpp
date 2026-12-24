#include <intrin.h>
#include "D2R/BlzString.h"

extern const char g_0000000141568C30[];   // 0x0000000141568C30
extern const char g_000000014171B5D8[];   // 0x000000014171B5D8

// The error the request would report (built and dropped here).
struct RpcError_140BF8A00
{
    const void* volatile pVtbl;             // 0x00
    String_1400357E0 tMessage;              // 0x08
    unsigned long long n30;                 // 0x30

    RpcError_140BF8A00() : pVtbl(g_000000014171B5D8) { n30 = 0; }
    ~RpcError_140BF8A00() { pVtbl = g_000000014171B5D8; }
};

struct RpcResult_140BF8A00
{
    char pad00[0x10];
    unsigned long long nError;              // 0x10
    const char* pMessage;                   // 0x18
};

struct Request_140BF8A00
{
    char pad00[0x40];
    RpcResult_140BF8A00* pResult;           // 0x40
    char pad48[0x18];
    bool bDone;                             // 0x60
};

struct RpcStatus_140BF8A00
{
    unsigned int nFirst;                    // 0x00
    unsigned int nSecond;                   // 0x04
};

struct Owner_140BF8A00;

// A shared object's reference counts (MSVC's _Ref_count_base layout).
struct RefCount_140BF8A00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

// Answers the "create characters" request with the RPC status, while its owner is alive.
struct Handler_140BF8A00
{
    void* pVtbl;                            // 0x00
    Owner_140BF8A00* pOwner;                // 0x08
    RefCount_140BF8A00* pRef;               // 0x10
    Request_140BF8A00* pRequest;            // 0x18

    void OnResult(const RpcStatus_140BF8A00& tStatusIn);
};

// 0x0000000140BF8A00
void Handler_140BF8A00::OnResult(const RpcStatus_140BF8A00& tStatusIn)
{
    RpcStatus_140BF8A00 tStatus = tStatusIn;
    RefCount_140BF8A00* pCount = pRef;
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
    Owner_140BF8A00* pAlive = pOwner;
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
        Request_140BF8A00* pReq = pRequest;
        pReq->pResult->nError = 0;
        pReq->pResult->pMessage = g_0000000141568C30;
        pReq->bDone = true;
    }
    else
    {
        Request_140BF8A00* pReq = pRequest;
        RpcError_140BF8A00 tError;
        pReq->pResult->nError = ((unsigned long long)tStatus.nFirst << 32) | tStatus.nSecond;
        pReq->pResult->pMessage = "[INTERNAL] CreateCharactersFromTemplatesResponse - RPC error";
        pReq->bDone = true;
    }
}
