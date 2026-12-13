// Forwards a stored request's fields to its handler and reports success.
struct sub_0000000140E500D0_Request
{
    void* pTarget;            // +0x000
    void* pContext;           // +0x008
    char aData[0x180];        // +0x010
    int nArg0;                // +0x190
    int nArg1;                // +0x194
    int nArg2;                // +0x198
};

void sub_0000000140E4FBA0(void* pTarget, void* pContext, void* pData, int nArg0, int nArg1, int nArg2);   // 0x0000000140E4FBA0

// 0x0000000140E500D0
int sub_0000000140E500D0(sub_0000000140E500D0_Request* pRequest)
{
    sub_0000000140E4FBA0(pRequest->pTarget, pRequest->pContext, pRequest->aData, pRequest->nArg0, pRequest->nArg1, pRequest->nArg2);
    return 1;
}
