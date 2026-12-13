// Runs the owner's callback over the request with two fixed handlers; when it refuses, reports the failure on the
// request through 0x140B44150.
struct sub_0000000140B46900_Owner;
typedef bool (*Callback_140B46850)(void* pContext, void* pUser, void* pArg, void* pData, int nSize, bool (*pfnA)(sub_0000000140B46900_Owner*, void*, int),
    void (*pfnB)(), void* pRequest);
struct Owner_140B46850
{
    void* pUnk00;
    void* pUser;                                // 0x08
    Callback_140B46850 pfnRun;                  // 0x10
    char aUnk18[0x10];
    void* pContext;                             // 0x28
};
struct Request_140B46850
{
    char aUnk00[0x48];
    void* pData;                                // 0x48
    int nSize;                                  // 0x50
};
extern const int g_000000014165C90C;   // 0x000000014165C90C

bool sub_0000000140B46900(sub_0000000140B46900_Owner* pOwner, void* pValue, int nValue);   // 0x0000000140B46900
void sub_0000000140B46920();   // 0x0000000140B46920
void sub_0000000140B44150(void* pTarget, int nValue);   // 0x0000000140B44150
// iblis: differs the tree has void() from a forwarder that passes nothing; this caller passes the request and a code in rcx/edx

// 0x0000000140B46850
void sub_0000000140B46850(Owner_140B46850* pOwner, void* pArg, Request_140B46850* pRequest)
{
    if (!pOwner->pfnRun(pOwner->pContext, pOwner->pUser, pArg, pRequest->pData, pRequest->nSize, sub_0000000140B46900,
            sub_0000000140B46920, pRequest))
        sub_0000000140B44150(pRequest, g_000000014165C90C);
}
