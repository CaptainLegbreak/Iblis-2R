extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Request_140B498E0;
void sub_0000000140B498E0(Request_140B498E0* pRequest);

struct Queue_140B498E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Post(void (*pFunction)(Request_140B498E0*), Request_140B498E0* pArgument);   // +0x10
};
struct Owner_140B498E0
{
    char aUnknown00[0xA00];
    Queue_140B498E0* pQueue;                // 0xA00
};

struct Request_140B498E0
{
    virtual void Slot0();
    virtual void Destroy();

    volatile long nRefs;                    // 0x08
    Owner_140B498E0* pOwner;                // 0x10
    void* pArgument;                        // 0x18
    void (*pCallback)(void* pContext, Owner_140B498E0* pOwner, void* pArgument);   // 0x20
    void* pContext;                         // 0x28
    unsigned char nStatus;                  // 0x30: 0 failed, 1 succeeded, 2 aborted
    unsigned char nUnknown31;                     // 0x31
    bool bAbort;                            // 0x32
    char aUnknown33[0x38 - 0x33];
    char aLink[0x10];                       // 0x38
    unsigned char nState;                   // 0x48
    char aUnknown49[0x2F0 - 0x49];
    bool bResult;                           // 0x2F0

    __forceinline void Finish(unsigned char nNewStatus)
    {
        nStatus = nNewStatus;
        nUnknown31 = 0;
        nState = 4;
        if (pCallback)
            pCallback(pContext, pOwner, pArgument);
    }
};

struct ThreadLock_140B2C8B0;
ThreadLock_140B2C8B0* sub_0000000140B2C8B0(ThreadLock_140B2C8B0* pLock);   // 0x0000000140B2C8B0
bool sub_0000000140B49A00(Request_140B498E0* pRequest);   // 0x0000000140B49A00

struct Ref_140B498E0
{
    Request_140B498E0* p;
    Ref_140B498E0(Request_140B498E0* pObject) : p(pObject)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    ~Ref_140B498E0()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->Destroy();
    }
};

__forceinline void Step(Request_140B498E0* pRequest)
{
    if (pRequest->bAbort)
    {
        pRequest->Finish(2);
        return;
    }
    bool bOk = true;
    switch (pRequest->nState)
    {
    case 1:
        bOk = sub_0000000140B49A00(pRequest);
        if (!bOk)
            return;
        break;
    case 3:
        bOk = pRequest->bResult;
        pRequest->nState = 4;
        break;
    }
    if (bOk)
    {
        pRequest->Finish(bOk);
        return;
    }
    if (pRequest->nState == 4)
    {
        pRequest->Finish(0);
        return;
    }
    pRequest->pOwner->pQueue->Post(sub_0000000140B498E0, pRequest);
}

// 0x0000000140B498E0
void sub_0000000140B498E0(Request_140B498E0* pRequest)
{
    void** pSlot = ((void**)sub_0000000140B2C8B0((ThreadLock_140B2C8B0*)pRequest->aLink));
    Ref_140B498E0 tRef(pRequest);
    Step(pRequest);
    if (pSlot)
        *pSlot = 0;
}
