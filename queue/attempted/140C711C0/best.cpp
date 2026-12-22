// 0x0000000140C711C0  completion callback: hand the reply to the request context

#include <intrin.h>

struct RefCount_0000000140C711C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;
    volatile long nWeaks;
};

struct Owner_0000000140C711C0;

struct Info_0000000140C711C0
{
    unsigned char pad0[0x54];
    unsigned int nValue;
    bool bHasValue;
};

struct State_0000000140C711C0
{
    unsigned char pad0[0x28];
    int nStatus;
    unsigned char pad2C[0xB0 - 0x2C];
    void* pReply;
};

struct Request_0000000140C711C0
{
    unsigned char pad0[8];
    Info_0000000140C711C0* pInfo;
    unsigned char pad10[8];
    int nState;
    unsigned char pad1C[0x40 - 0x1C];
    State_0000000140C711C0* pState;
    unsigned char pad48[8];
    int bDone;
    unsigned char pad54[4];
    unsigned char sink[8];
};

struct Body_0000000140C711C0
{
    unsigned char pad0[0x40];
    void* pReply;
};

struct Result_0000000140C711C0
{
    unsigned char pad0[0x18];
    Body_0000000140C711C0** ppBody;
    int nCount;
};

void sub_0000000140C1EED0(void* pSink, unsigned char nKind, Body_0000000140C711C0* pBody, unsigned int nValue);   // 0x0000000140C1EED0

struct Callback_0000000140C711C0
{
    void* pVtbl;
    Owner_0000000140C711C0* pOwner;
    RefCount_0000000140C711C0* pOwnerRep;
    Request_0000000140C711C0* pRequest;
    unsigned char nKind;
};

// 0x0000000140C711C0
void sub_0000000140C711C0(Callback_0000000140C711C0* pThis, const int* pError, Result_0000000140C711C0* pResult)
{
    int nError = *pError;
    RefCount_0000000140C711C0* pRep = pThis->pOwnerRep;
    if (!pRep)
        return;
    for (;;)
    {
        long n = pRep->nUses;
        if (n == 0)
            return;
        if (_InterlockedCompareExchange(&pRep->nUses, n + 1, n) == n)
            break;
    }
    Owner_0000000140C711C0* pOwner = pThis->pOwner;
    if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
    {
        pRep->Destroy();
        if (_InterlockedExchangeAdd(&pRep->nWeaks, -1) - 1 == 0)
            pRep->DeleteThis();
    }
    if (!pOwner)
        return;

    Request_0000000140C711C0* pRequest = pThis->pRequest;
    State_0000000140C711C0* pState = pRequest->pState;
    if (nError != 0)
    {
        pState->nStatus = 0x13;
    }
    else if (pResult->nCount > 0)
    {
        unsigned int nValue = pRequest->pInfo->bHasValue ? pRequest->pInfo->nValue : 0;
        sub_0000000140C1EED0(pRequest->sink, pThis->nKind, *pResult->ppBody, nValue);
        pState->pReply = (*pResult->ppBody)->pReply;
        pRequest->bDone = 1;
        return;
    }
    else
    {
        pState->nStatus = 0x14;
    }
    pRequest->nState = 3;
}
