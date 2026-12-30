#include <intrin.h>
#include <atomic>

// A shared object's reference counts.
struct RefCount_140BF8A00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    bool AddRefIfUsed()
    {
        int nCount;
        do
        {
            nCount = nUses;
            if (nCount == 0)
                return false;
        } while (_InterlockedCompareExchange((long*)&nUses, nCount + 1, nCount) != nCount);
        return true;
    }
    void Release()
    {
        if (nUses-- == 1)
        {
            Destroy();
            if (nWeaks.fetch_sub(1) - 1 == 0)
                DeleteThis();
        }
    }
};

struct Shared_140BF8A00
{
    void* pObject;
    RefCount_140BF8A00* pRep;
    Shared_140BF8A00() : pObject(nullptr), pRep(nullptr) {}
    ~Shared_140BF8A00()
    {
        if (pRep)
            pRep->Release();
    }
    void* Get() const { return pObject; }
};

struct Weak_140BF8A00
{
    void* pObject;                          // 0x00
    RefCount_140BF8A00* pRep;               // 0x08

    Shared_140BF8A00 Lock() const
    {
        Shared_140BF8A00 tShared;
        tShared.pRep = pRep;
        if (tShared.pRep)
        {
            if (tShared.pRep->AddRefIfUsed())
                tShared.pObject = pObject;
            else
                tShared.pRep = nullptr;
        }
        return tShared;
    }
};

#include "D2R/BlzString.h"

extern const char g_debug[];   // 0x0000000141568C30
extern void* g_000000014171B5D8[];   // 0x000000014171B5D8

// The error the request would report (built and dropped here).
struct RpcError_140BF8A00
{
    const void* pVtbl;             // 0x00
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

    void Finish(unsigned long long nError, const char* pMessage)
    {
        pResult->nError = nError;
        pResult->pMessage = pMessage;
        bDone = true;
    }
};

struct RpcStatus_140BF8A00
{
    unsigned int nFirst;                    // 0x00
    unsigned int nSecond;                   // 0x04
};

// Answers the "create characters" request with the RPC status, while its owner is alive.
struct Handler_140BF8A00
{
    void* pVtbl;                            // 0x00
    Weak_140BF8A00 tOwner;                  // 0x08
    Request_140BF8A00* pRequest;            // 0x18

    void sub_0000000140BF8A00(const RpcStatus_140BF8A00& tStatusIn);
};

// 0x0000000140BF8A00
void Handler_140BF8A00::sub_0000000140BF8A00(const RpcStatus_140BF8A00& tStatusIn)
{
    const RpcStatus_140BF8A00 tStatus = tStatusIn;
    void* const pAlive = tOwner.Lock().Get();
    if (!pAlive)
        return;
    if (tStatus.nFirst == 0 && tStatus.nSecond == 0)
    {
        pRequest->Finish(0, g_debug);
        return;
    }
    Request_140BF8A00* const pReq = pRequest;
    RpcError_140BF8A00 tError;
    pReq->Finish(((unsigned long long)tStatus.nFirst << 32) | tStatus.nSecond, "[INTERNAL] CreateCharactersFromTemplatesResponse - RPC error");
}
