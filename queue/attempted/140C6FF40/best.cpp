#include <intrin.h>

// The control block of the handler's weak reference: two slots, then destroy-the-object and delete-this.
struct RefCount_140C6FF40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C

    bool IncrefNz()
    {
        long nCount = __iso_volatile_load32(reinterpret_cast<volatile int*>(&nUses));
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    void Decwref()
    {
        if (_InterlockedDecrement(&nWeaks) == 0)
            DeleteThis();
    }
    void Decref()
    {
        if (_InterlockedDecrement(&nUses) == 0)
        {
            Destroy();
            Decwref();
        }
    }
};

struct RpcResult_140C6FF40
{
    char pad00[0x10];
    unsigned long long nError;              // 0x10
    const char* pMessage;                   // 0x18
};

struct Request_140C6FF40
{
    char pad00[0x40];
    RpcResult_140C6FF40* pResult;           // 0x40
    char pad48[0x18];
    int nState;                             // 0x60
};

struct Handler_140C6FF40
{
    void* pVtbl;                            // 0x00
    void* pOwner;                           // 0x08   weak reference: the object
    RefCount_140C6FF40* pRef;               // 0x10   weak reference: the control block
    Request_140C6FF40* pRequest;            // 0x18
};

struct RpcStatus_140C6FF40
{
    unsigned int nFirst;                    // 0x00
    unsigned int nSecond;                   // 0x04
};

extern const char g_00000001415F6C40[];   // 0x00000001415f6c40

// The DeleteCharacter RPC's completion: when the owner is still alive, records the status (0 with an empty message,
// or the two status words as one error with its message) and marks the request done (1) or failed (-1).
// 0x0000000140C6FF40
void sub_0000000140C6FF40(Handler_140C6FF40* pThis, const RpcStatus_140C6FF40* pStatus)
{
    RefCount_140C6FF40* pRef = pThis->pRef;
    RpcStatus_140C6FF40 tStatus = *pStatus;
    if (!pRef)
        return;
    long nCount = pRef->nUses;
retry:
    if (nCount == 0)
        return;
    {
        const long nOld = _InterlockedCompareExchange(&pRef->nUses, nCount + 1, nCount);
        if (nOld != nCount)
        {
            nCount = nOld;
            goto retry;
        }
    }
    void* pOwner = pThis->pOwner;
    pRef->Decref();
    if (!pOwner)
        return;
    Request_140C6FF40* pRequest;
    if (tStatus.nFirst == 0 && tStatus.nSecond == 0)
    {
        pRequest = pThis->pRequest;
        pRequest->pResult->nError = 0;
        pRequest->pResult->pMessage = g_00000001415F6C40;
        pRequest->nState = 1;
        return;
    }
    pRequest = pThis->pRequest;
    unsigned long long nError = ((unsigned long long)tStatus.nFirst << 32) | tStatus.nSecond;
    pRequest->pResult->nError = nError;
    pRequest->pResult->pMessage = "[INTERNAL] DeleteCharacter - RPC error";
    pRequest->nState = nError ? -1 : 1;
}
