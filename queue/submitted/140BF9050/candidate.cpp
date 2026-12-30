// The CreateCharacter RPC's completion: hands the new character, or the RPC error, to the request while its owner is alive.
#include <intrin.h>
#include <atomic>

// A shared object's reference counts.
struct RefCount_140BF9050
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

struct Shared_140BF9050
{
    void* pObject;
    RefCount_140BF9050* pRep;
    Shared_140BF9050() : pObject(nullptr), pRep(nullptr) {}
    ~Shared_140BF9050()
    {
        if (pRep)
            pRep->Release();
    }
    void* Get() const { return pObject; }
};

struct Weak_140BF9050
{
    void* pObject;                          // 0x00
    RefCount_140BF9050* pRep;               // 0x08

    Shared_140BF9050 Lock() const
    {
        Shared_140BF9050 tShared;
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

void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
extern const char g_debug[];   // 0x0000000141568C30

struct RpcResult_140BF9050
{
    char pad00[0x10];
    unsigned long long nError;              // 0x10
    const char* pMessage;                   // 0x18
};
struct CreateResult_140BF9050 : RpcResult_140BF9050
{
    char pad20[0x10];
    const void* pCharacter;                 // 0x30
};

struct Request_140BF9050
{
    char pad00[0x40];
    RpcResult_140BF9050* pResult;           // 0x40
    char pad48[0x18];
    bool bDone;                             // 0x60

    CreateResult_140BF9050* GetCreateResult() { return static_cast<CreateResult_140BF9050*>(pResult); }
    void Finish(unsigned long long nError, const char* pMessage, const void* pCharacter)
    {
        pResult->nError = nError;
        pResult->pMessage = pMessage;
        if (CreateResult_140BF9050* const pCreate = GetCreateResult())
            pCreate->pCharacter = pCharacter;
        else
            sub_0000000140B57020("CreateCharacterRequest", 4, "<>", 0, "D2BackendServices: NetworkStateRequest: Create Character: Could not reinterpret request result. Was TriggerInternal called?");
        bDone = true;
    }
};

struct RpcStatus_140BF9050
{
    unsigned int nFirst;                    // 0x00
    unsigned int nSecond;                   // 0x04
};

struct Reply_140BF9050
{
    char pad00[0x38];
    const void* pCharacter;                 // 0x38
};

struct Handler_140BF9050
{
    void* pVtbl;                            // 0x00
    Weak_140BF9050 tOwner;                  // 0x08
    Request_140BF9050* pRequest;            // 0x18

    void sub_0000000140BF9050(const RpcStatus_140BF9050& tStatusIn, const Reply_140BF9050* pReply);
};

// 0x0000000140BF9050
void Handler_140BF9050::sub_0000000140BF9050(const RpcStatus_140BF9050& tStatusIn, const Reply_140BF9050* pReply)
{
    const RpcStatus_140BF9050 tStatus = tStatusIn;
    void* const pAlive = tOwner.Lock().Get();
    if (!pAlive)
        return;
    if (tStatus.nFirst == 0 && tStatus.nSecond == 0)
    {
        pRequest->Finish(0, g_debug, pReply->pCharacter);
        return;
    }
    pRequest->Finish(((unsigned long long)tStatus.nFirst << 32) | tStatus.nSecond, "[INTERNAL] CreateCharacter - RPC error", nullptr);
}
