#include <intrin.h>

extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)

// A shared object's reference counts.
struct RefCount_140C6F480
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C

    __forceinline bool IncrefNz()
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
    __forceinline void Decref()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
                DeleteThis();
        }
    }
};

struct Shared_140C6F480
{
    void* pObject;
    RefCount_140C6F480* pRep;
    __forceinline ~Shared_140C6F480()
    {
        if (pRep)
            pRep->Decref();
    }
};

struct Weak_140C6F480
{
    void* pObject;                          // 0x00
    RefCount_140C6F480* pRep;               // 0x08

    __forceinline Shared_140C6F480 Lock() const
    {
        Shared_140C6F480 tShared;
        tShared.pObject = nullptr;
        tShared.pRep = nullptr;
        RefCount_140C6F480* pCount = pRep;
        if (pCount && pCount->IncrefNz())
        {
            tShared.pObject = pObject;
            tShared.pRep = pCount;
        }
        return tShared;
    }
};

void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct String_140C6F480
{
    char aData[0x28];
};

struct State_140C6F480
{
    char pad00[0x10];
    void* p10;                              // 0x10
    const char* pDefault;                   // 0x18
    char pad20[0x10];
    String_140C6F480 tText;                 // 0x30
};

struct Owner_140C6F480
{
    char pad00[0x18];
    int nStatus;                            // 0x18
    char pad1C[0x40 - 0x1C];
    State_140C6F480* pState;                // 0x40
};

union Status_140C6F480
{
    struct
    {
        int nCode;
        int nCategory;
    };
    unsigned long long nValue;
};

struct Reply_140C6F480
{
    char pad00[0x38];
    const char** ppText;                    // 0x38
};

struct Request_140C6F480
{
    void* pVtbl;                            // 0x00
    Owner_140C6F480* pOwner;                // 0x08
    Weak_140C6F480 tSelf;                   // 0x10
};

// On success, and while the requester is still alive, stores the reply's text on the owner's state and marks
// the owner done (status 3).
// 0x0000000140C6F480
void sub_0000000140C6F480(Request_140C6F480* pRequest, const Status_140C6F480* pStatus, Reply_140C6F480* pReply)
{
    Status_140C6F480 tStatus = *pStatus;
    if (tStatus.nCode || tStatus.nCategory)
        return;
    if (!pRequest->tSelf.Lock().pObject)
        return;
    Owner_140C6F480* pOwner = pRequest->pOwner;
    const char* szText = *pReply->ppText;
    pOwner->pState->p10 = nullptr;
    pOwner->pState->pDefault = g_00000001415F6C40;
    if (State_140C6F480* pState = pOwner->pState)
    {
        unsigned long long nLength = 0;
        while (szText[nLength])
            ++nLength;
        sub_0000000140069E00(&pState->tText, szText, nLength);
    }
    pOwner->nStatus = 3;
}
