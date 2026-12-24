// Runs the owner's callback over the request with two fixed handlers; when it refuses, reports the failure on the
// request through 0x140ACA190.
struct sub_0000000140ACC9A0_Owner;
typedef bool (*Callback_140ACC8F0)(void* pContext, void* pUser, void* pArg, void* pData, int nSize, bool (*pfnA)(sub_0000000140ACC9A0_Owner*, void*, int),
    void (*pfnB)(), void* pRequest);
struct Owner_140ACC8F0
{
    void* pUnk00;
    void* pUser;                                // 0x08
    Callback_140ACC8F0 pfnRun;                  // 0x10
    char aUnk18[0x10];
    void* pContext;                             // 0x28
};
struct Request_140ACC8F0
{
    char aUnk00[0x48];
    void* pData;                                // 0x48
    int nSize;                                  // 0x50
};
extern const int g_000000014157AABC;   // 0x000000014157AABC

bool sub_0000000140ACC9A0(sub_0000000140ACC9A0_Owner* pOwner, void* pValue, int nValue);   // 0x0000000140ACC9A0
void sub_0000000140ACC9C0();   // 0x0000000140ACC9C0
void sub_0000000140ACA190(void* pTarget, int nValue);   // 0x0000000140ACA190
// iblis: differs the tree has void() from a forwarder that passes nothing; this caller passes the request and a code in rcx/edx

// 0x0000000140ACC8F0
void sub_0000000140ACC8F0(Owner_140ACC8F0* pOwner, void* pArg, Request_140ACC8F0* pRequest)
{
    if (!pOwner->pfnRun(pOwner->pContext, pOwner->pUser, pArg, pRequest->pData, pRequest->nSize, sub_0000000140ACC9A0,
            sub_0000000140ACC9C0, pRequest))
        sub_0000000140ACA190(pRequest, g_000000014157AABC);
}
