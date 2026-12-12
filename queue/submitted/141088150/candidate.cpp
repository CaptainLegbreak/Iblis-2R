// Calls the given handler with the stored request fields.

struct Request
{
    void* pContext;
    unsigned char pad8[8];
    unsigned int nType;
    unsigned char pad14[12];
    unsigned int nSize;
    unsigned char pad24[12];
    void* pData;
    unsigned char pad38[8];
    void* pUser;
};

typedef int (*Handler)(void* pContext, unsigned int nType, unsigned int nSize, void* pData, void* pUser);

// 0x0000000141088150
int sub_0000000141088150(Request* pRequest, void* pUnused, Handler pfnHandler)
{
    return pfnHandler(pRequest->pContext, pRequest->nType, pRequest->nSize, pRequest->pData, pRequest->pUser);
}
