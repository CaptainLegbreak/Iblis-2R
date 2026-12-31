#include <intrin.h>
#include <atomic>
#include <string.h>

// A shared object's reference counts.
struct RefCount_140BF4030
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
            if (nWeaks-- == 1)
                DeleteThis();
        }
    }
};

struct Shared_140BF4030
{
    void* pObject;
    RefCount_140BF4030* pRep;
    Shared_140BF4030() : pObject(nullptr), pRep(nullptr) {}
    ~Shared_140BF4030()
    {
        if (pRep)
            pRep->Release();
    }
    void* Get() const { return pObject; }
};

struct Weak_140BF4030
{
    void* pObject;                          // 0x00
    RefCount_140BF4030* pRep;               // 0x08

    Shared_140BF4030 Lock() const
    {
        Shared_140BF4030 tShared;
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

extern const char g_debug[];   // 0x0000000141568C30

// A text and its length.
struct View_140BF4030
{
    const char* pText;
    unsigned long long nLength;
    View_140BF4030(const char* sz) : pText(sz), nLength(*sz ? strlen(sz) : 0) {}
};
struct String_1400357E0
{
    char aData[0x28];

    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    void Set(const View_140BF4030& tText) { assign(tText.pText, tText.nLength); }
    String_1400357E0& operator=(const char* sz)
    {
        Set(View_140BF4030(sz));
        return *this;
    }
};

struct State_140BF4030
{
    char pad00[0x10];
    void* p10;                              // 0x10
    const char* pDefault;                   // 0x18
    char pad20[0x10];
    String_1400357E0 tText;                 // 0x30
};

struct Owner_140BF4030
{
    char pad00[0x18];
    int nStatus;                            // 0x18
    char pad1C[0x40 - 0x1C];
    State_140BF4030* pState;                // 0x40
};

union Status_140BF4030
{
    struct
    {
        int nCode;
        int nCategory;
    };
    unsigned long long nValue;
};

struct Reply_140BF4030
{
    char pad00[0x38];
    const char** ppText;                    // 0x38
};

struct Request_140BF4030
{
    void* pVtbl;                            // 0x00
    Owner_140BF4030* pOwner;                // 0x08
    Weak_140BF4030 tSelf;                   // 0x10
};

// On success, and while the requester is still alive, stores the reply's text on the owner's state and marks
// the owner done (status 3).
// 0x0000000140BF4030
void sub_0000000140BF4030(Request_140BF4030* pRequest, const Status_140BF4030* pStatus, Reply_140BF4030* pReply)
{
    Status_140BF4030 tStatus = *pStatus;
    if (tStatus.nCode || tStatus.nCategory)
        return;
    void* const p = pRequest->tSelf.Lock().Get();
    if (!p)
        return;
    Owner_140BF4030* pOwner = pRequest->pOwner;
    const char* szText = *pReply->ppText;
    pOwner->pState->p10 = nullptr;
    pOwner->pState->pDefault = g_debug;
    if (State_140BF4030* pState = pOwner->pState)
        pState->tText = szText;
    pOwner->nStatus = 3;
}
