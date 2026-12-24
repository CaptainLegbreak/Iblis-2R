// 0x0000000140BF5D70  completion callback: hand the reply to the request context

#include <intrin.h>

struct RefCount_0000000140BF5D70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;
    volatile long nWeaks;
};

struct Owner_0000000140BF5D70;

struct Info_0000000140BF5D70
{
    unsigned char pad0[0x54];
    unsigned int nValue;
    bool bHasValue;
};

struct State_0000000140BF5D70
{
    unsigned char pad0[0x28];
    int nStatus;
    unsigned char pad2C[0xB0 - 0x2C];
    void* pReply;
};

struct Request_0000000140BF5D70
{
    unsigned char pad0[8];
    Info_0000000140BF5D70* pInfo;
    unsigned char pad10[8];
    int nState;
    unsigned char pad1C[0x40 - 0x1C];
    State_0000000140BF5D70* pState;
    unsigned char pad48[8];
    int bDone;
    unsigned char pad54[4];
    unsigned char sink[8];
};

struct Body_0000000140BF5D70
{
    unsigned char pad0[0x40];
    void* pReply;
};

struct Result_0000000140BF5D70
{
    unsigned char pad0[0x18];
    Body_0000000140BF5D70** ppBody;
    int nCount;
};

void sub_0000000140BA4200(void* pSink, unsigned char nKind, Body_0000000140BF5D70* pBody, unsigned int nValue);   // 0x0000000140BA4200

struct Callback_0000000140BF5D70
{
    void* pVtbl;
    Owner_0000000140BF5D70* pOwner;
    RefCount_0000000140BF5D70* pOwnerRep;
    Request_0000000140BF5D70* pRequest;
    unsigned char nKind;
};

// 0x0000000140BF5D70
void sub_0000000140BF5D70(Callback_0000000140BF5D70* pThis, const int* pError, Result_0000000140BF5D70* pResult)
{
    int nError = *pError;
    RefCount_0000000140BF5D70* pRep = pThis->pOwnerRep;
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
    Owner_0000000140BF5D70* pOwner = pThis->pOwner;
    if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
    {
        pRep->Destroy();
        if (_InterlockedExchangeAdd(&pRep->nWeaks, -1) - 1 == 0)
            pRep->DeleteThis();
    }
    if (!pOwner)
        return;

    Request_0000000140BF5D70* pRequest = pThis->pRequest;
    State_0000000140BF5D70* pState = pRequest->pState;
    if (nError != 0)
    {
        pState->nStatus = 0x13;
    }
    else if (pResult->nCount > 0)
    {
        unsigned int nValue = pRequest->pInfo->bHasValue ? pRequest->pInfo->nValue : 0;
        sub_0000000140BA4200(pRequest->sink, pThis->nKind, *pResult->ppBody, nValue);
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
