// Hands the character list reply, or the RPC error with an empty reply, to the request while its owner is alive.
#include <intrin.h>
#include <atomic>

// A shared object's reference counts.
struct RefCount_140BF8000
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

struct Shared_140BF8000
{
    void* pObject;
    RefCount_140BF8000* pRep;
    Shared_140BF8000() : pObject(nullptr), pRep(nullptr) {}
    ~Shared_140BF8000()
    {
        if (pRep)
            pRep->Release();
    }
    void* Get() const { return pObject; }
};

struct Weak_140BF8000
{
    void* pObject;                          // 0x00
    RefCount_140BF8000* pRep;               // 0x08

    Shared_140BF8000 Lock() const
    {
        Shared_140BF8000 tShared;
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
extern const char g_000000014171BAB8[];   // 0x000000014171BAB8

// A protobuf repeated field.
struct Array_1406B4820
{
    void* pArena;                           // 0x00
    void* pElements;                        // 0x08
    int nCount;                             // 0x10

    Array_1406B4820() : pArena(nullptr), pElements(nullptr), nCount(0) {}
    ~Array_1406B4820();
};
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820
inline Array_1406B4820::~Array_1406B4820() { sub_00000001406B4820(this); }

// The reply message (an empty one is built when the request failed).
struct Reply_140BF8000
{
    const void* pVtbl;                      // 0x00
    String_1400357E0 tUnknown;              // 0x08
    unsigned long long n30;                 // 0x30
    Array_1406B4820 tItems;                 // 0x38
    int n50;                                // 0x50

    Reply_140BF8000() : pVtbl(g_000000014171BAB8) { n30 = 0; n50 = 0; } 
    ~Reply_140BF8000() { pVtbl = g_000000014171BAB8; }
};

struct Request_140BF8000
{
    void sub_0000000140BF74E0(unsigned long long nError, const char* pMessage, const Reply_140BF8000* pReply);   // 0x0000000140BF74E0
};

struct RpcStatus_140BF8000
{
    unsigned int nFirst;                    // 0x00
    unsigned int nSecond;                   // 0x04
};

struct Handler_140BF8000
{
    void* pVtbl;                            // 0x00
    Weak_140BF8000 tOwner;                  // 0x08
    Request_140BF8000* pRequest;            // 0x18

    void sub_0000000140BF8000(const RpcStatus_140BF8000& tStatusIn, const Reply_140BF8000* pReply);
};

// 0x0000000140BF8000
void Handler_140BF8000::sub_0000000140BF8000(const RpcStatus_140BF8000& tStatusIn, const Reply_140BF8000* pReply)
{
    const RpcStatus_140BF8000 tStatus = tStatusIn;
    void* const pAlive = tOwner.Lock().Get();
    if (!pAlive)
        return;
    if (tStatus.nFirst == 0 && tStatus.nSecond == 0)
    {
        pRequest->sub_0000000140BF74E0(0, g_debug, pReply);
        return;
    }
    Reply_140BF8000 tEmpty;
    pRequest->sub_0000000140BF74E0(((unsigned long long)tStatus.nFirst << 32) | tStatus.nSecond, "[INTERNAL] ReadCharacterList - RPC error", &tEmpty);
}
