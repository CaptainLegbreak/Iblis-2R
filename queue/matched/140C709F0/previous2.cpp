// iblis: lang:c
#include <stddef.h>

typedef struct RpcResult_0000000140C709F0 RpcResult_0000000140C709F0;
typedef struct Request_0000000140C709F0 Request_0000000140C709F0;
typedef struct Handler_0000000140C709F0 Handler_0000000140C709F0;
typedef struct RpcStatus_0000000140C709F0 RpcStatus_0000000140C709F0;

extern const char g_00000001415F6C40[];   // 0x00000001415f6c40

struct RpcResult_0000000140C709F0
{
    char pad00[0x10];
    unsigned long long nError;      // +0x10
    const char* pMessage;           // +0x18
    char pad20[8];
    int nStatus;                    // +0x28
};

struct Request_0000000140C709F0
{
    char pad00[0x40];
    RpcResult_0000000140C709F0* pResult;   // +0x40
    char pad48[8];
    int nState;                     // +0x50
};

struct Handler_0000000140C709F0
{
    void* pVtbl;                    // +0x00
    Request_0000000140C709F0* pRequest;    // +0x08
};

struct RpcStatus_0000000140C709F0
{
    unsigned int nFirst;            // +0x00
    unsigned int nSecond;           // +0x04
};

static inline void SetError(RpcResult_0000000140C709F0* pResult, RpcStatus_0000000140C709F0 tStatus)
{
    pResult->nError = ((unsigned long long)tStatus.nFirst << 32) | tStatus.nSecond;
}

// 0x0000000140C709F0
void sub_0000000140C709F0(Handler_0000000140C709F0* pThis, const RpcStatus_0000000140C709F0* pStatus)
{
    RpcStatus_0000000140C709F0 tStatus = *pStatus;
    Request_0000000140C709F0* pRequest;
    const char* pMessage;
    if (tStatus.nFirst == 0 && tStatus.nSecond == 0)
    {
        pRequest = pThis->pRequest;
        SetError(pRequest->pResult, tStatus);
        pMessage = g_00000001415F6C40;
    }
    else
    {
        pRequest = pThis->pRequest;
        SetError(pRequest->pResult, tStatus);
        pMessage = "[INTERNAL] SetCharacterName - RPC error";
    }
    pRequest->pResult->pMessage = pMessage;
    pRequest->nState = 1;
    if (pRequest->pResult->nError)
    {
        pRequest->pResult->nStatus = 0x16;
        pRequest->nState = 2;
    }
}
