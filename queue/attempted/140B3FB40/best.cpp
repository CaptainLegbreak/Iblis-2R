extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);

struct Owner_140B3FB40
{
    char pad00[0x08];
    char tPending[0x98];                     // 0x08
    char tLock[0x08];                        // 0xA0
    char* pContext;                          // 0xA8
};

struct Request_140B3FB40
{
    Owner_140B3FB40* pOwner;                 // 0x00
    void (*pfnCallback)(void* pUser, bool bResult);   // 0x08
    void* pUser;                             // 0x10
};

int sub_0000000140B616D0(void* pTable, void* pKey, int* pOut, int nFlags);   // 0x0000000140B616D0
bool sub_0000000140B31BB0(int nResult);   // 0x0000000140B31BB0
void sub_0000000140BC8180(void* pList, Request_140B3FB40* pRequest);   // 0x0000000140BC8180

// 0x0000000140B3FB40
void sub_0000000140B3FB40(Request_140B3FB40* pRequest, void* pUnused, void* pKey)
{
    int nOut = 0;
    int nResult = sub_0000000140B616D0(pRequest->pOwner->pContext + 0xF0, pKey, &nOut, 0);
    if (pRequest->pfnCallback)
        pRequest->pfnCallback(pRequest->pUser, sub_0000000140B31BB0(nResult));
    Owner_140B3FB40* pOwner = pRequest->pOwner;
    AcquireSRWLockExclusive(pOwner->tLock);
    sub_0000000140BC8180(pOwner->tPending, pRequest);
    ReleaseSRWLockExclusive(pOwner->tLock);
}
