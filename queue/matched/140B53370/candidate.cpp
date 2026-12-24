// Calls the run-time resolved entry point with the request's stored handles, the caller's argument, and the
// request's flags and parameter block.

struct ResolvedCall
{
    void* pHandle;
    unsigned int nFlags;
    unsigned char aParams[12];
    void* pContext;
    void* pTarget;
};

typedef int (*EntryPoint)(void* pContext, void* pTarget, void* pArgument, void* pHandle, unsigned int nFlags, void* pParams);
extern EntryPoint g_0000000141E3F548;   // 0x0000000141E3F548

// 0x0000000140B53370
int sub_0000000140B53370(ResolvedCall* pRequest, void** ppArgument)
{
    return g_0000000141E3F548(pRequest->pContext, pRequest->pTarget, *ppArgument, pRequest->pHandle, pRequest->nFlags,
                         pRequest->aParams);
}
