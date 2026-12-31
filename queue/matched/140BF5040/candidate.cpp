#include <intrin.h>
#include <atomic>

// A shared object's reference counts.
struct RefCount_140BF5040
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
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            if (nWeaks.fetch_sub(1) - 1 == 0)
                DeleteThis();
        }
    }
};

struct Shared_140BF5040
{
    void* pObject;
    RefCount_140BF5040* pRep;
    Shared_140BF5040() : pObject(nullptr), pRep(nullptr) {}
    ~Shared_140BF5040()
    {
        if (pRep)
            pRep->Release();
    }
    void* Get() const { return pObject; }
};

struct Weak_140BF5040
{
    void* pObject;                          // 0x00
    RefCount_140BF5040* pRep;               // 0x08

    Shared_140BF5040 Lock() const
    {
        Shared_140BF5040 tShared;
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

struct RpcStatus_140BF5040
{
    unsigned int nFirst;                    // 0x00
    unsigned int nSecond;                   // 0x04
};

struct RpcResult_140BF5040
{
    char pad00[0x10];
    unsigned long long nError;              // 0x10
    const char* pMessage;                   // 0x18
};

struct Request_140BF5040
{
    char pad00[0x40];
    RpcResult_140BF5040* pResult;           // 0x40
    char pad48[0x18];
    int nState;                             // 0x60

    void Finish(unsigned long long nError, const char* pMessage)
    {
        pResult->nError = nError;
        pResult->pMessage = pMessage;
        nState = nError ? 2 : 1;
    }
};

struct Handler_140BF5040
{
    void* pVtbl;                            // 0x00
    Weak_140BF5040 tOwner;                  // 0x08
    Request_140BF5040* pRequest;            // 0x18
};

// The ConvertCharacter RPC's completion: when the owner is still alive, records the status (0, or the two status
// words as one error with its message) and marks the request done (1) or failed (2).
// 0x0000000140BF5040
void sub_0000000140BF5040(Handler_140BF5040* pThis, const RpcStatus_140BF5040* pStatus)
{
    const RpcStatus_140BF5040 tStatus = *pStatus;
    void* const pOwner = pThis->tOwner.Lock().Get();
    if (!pOwner)
        return;
    if (tStatus.nFirst == 0 && tStatus.nSecond == 0)
    {
        pThis->pRequest->Finish(0, nullptr);
        return;
    }
    pThis->pRequest->Finish(((unsigned long long)tStatus.nFirst << 32) | tStatus.nSecond, "[INTERNAL] ConvertCharacter - RPC error");
}
