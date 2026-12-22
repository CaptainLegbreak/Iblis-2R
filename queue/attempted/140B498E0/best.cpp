#include <atomic>

struct Request_140B498E0;
typedef void (*Step_140B498E0)(Request_140B498E0* pRequest);

struct Scheduler_140B498E0
{
    virtual void vf00(); virtual void vf08();
    virtual void Post(Step_140B498E0 pfnStep, Request_140B498E0* pRequest);   // 0x10
};
struct Owner_140B498E0
{
    char pad0[0xA00];
    Scheduler_140B498E0* pScheduler;        // 0xA00
};

struct Request_140B498E0
{
    virtual void vf00();
    virtual void Destroy();                 // 0x08
    std::atomic<int> nRefs;                 // 0x08
    char padC[4];
    Owner_140B498E0* pOwner;                // 0x10
    void* pUser;                            // 0x18
    void (*pfnDone)(void* pContext, Owner_140B498E0* pOwner, void* pUser);   // 0x20
    void* pContext;                         // 0x28
    unsigned char nResult;                  // 0x30
    unsigned char nDetail;                  // 0x31
    bool bCancelled;                        // 0x32
    char pad33[5];
    char tLock[0x10];                       // 0x38
    std::atomic<unsigned char> nState;      // 0x48
    char pad49[0x2F0 - 0x49];
    unsigned char nFinalResult;             // 0x2F0
};
void** sub_0000000140B2C8B0(void* pLock);   // 0x0000000140B2C8B0
bool sub_0000000140B49A00(Request_140B498E0* pRequest);   // 0x0000000140B49A00

// A counted reference held for the length of a step.
struct Ref_140B498E0
{
    Request_140B498E0* p;
    explicit Ref_140B498E0(Request_140B498E0* pRequest) : p(pRequest)
    {
        if (p)
            p->nRefs.fetch_add(1);
    }
    ~Ref_140B498E0()
    {
        if (p && p->nRefs.fetch_sub(1) == 1)
            p->Destroy();
    }
};

inline void Finish_140B498E0(Request_140B498E0* pRequest)
{
    void (*pfnDone)(void*, Owner_140B498E0*, void*) = pRequest->pfnDone;
    pRequest->nState.store(4, std::memory_order_relaxed);
    if (pfnDone)
        pfnDone(pRequest->pContext, pRequest->pOwner, pRequest->pUser);
}

// One step of a request: finish it when cancelled or when its work is done, otherwise post the next step.
// 0x0000000140B498E0
void sub_0000000140B498E0(Request_140B498E0* pRequest)
{
    void** ppHolder = sub_0000000140B2C8B0(pRequest->tLock);
    Ref_140B498E0 tRef(pRequest);
    if (pRequest->bCancelled) {
        pRequest->nResult = 2;
        pRequest->nDetail = 0;
        Finish_140B498E0(pRequest);
    } else {
        unsigned char nResult = 1;
        switch (pRequest->nState.load(std::memory_order_relaxed)) {
        case 1:
            nResult = sub_0000000140B49A00(pRequest);
            if (!nResult)
                goto done;
            break;
        case 3:
            nResult = pRequest->nFinalResult;
            pRequest->nState.store(4, std::memory_order_relaxed);
            break;
        }
        if (nResult) {
            pRequest->nResult = nResult;
            pRequest->nDetail = 0;
            Finish_140B498E0(pRequest);
        } else if (pRequest->nState.load(std::memory_order_relaxed) == 4) {
            pRequest->nResult = 0;
            pRequest->nDetail = 0;
            Finish_140B498E0(pRequest);
        } else {
            pRequest->pOwner->pScheduler->Post(sub_0000000140B498E0, pRequest);
        }
    }
done:
    if (ppHolder)
        *ppHolder = nullptr;
}
