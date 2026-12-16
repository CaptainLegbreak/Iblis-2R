// 0x0000000140B4DF90  finishes an async request: reads its transferred size, reports success, short transfer (3) or the error through the request's callback, then returns the request to its owner's pool under the owner's lock

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Owner_140B4DF90
{
    char unk0x00[0x10];
    char aPool[0xA8 - 0x10];                // 0x10
    _RTL_SRWLOCK tLock;                     // 0xA8
    char unk0xB0[0xD0 - 0xB0];
    void* pHandle;                          // 0xD0
};

struct Request_140B4DF90
{
    Owner_140B4DF90* pOwner;                // 0x00
    char unk0x08[0x18 - 0x08];
    unsigned long long nExpected;           // 0x18
    void (*pfnDone)(void* pContext, unsigned char nStatus);   // 0x20
    void* pContext;                         // 0x28
};

int sub_0000000140B5E980(void* pHandle, void* pOverlapped, unsigned int* pnTransferred);   // 0x0000000140B5E980
unsigned char sub_0000000140B31BB0(unsigned int nGroup);   // 0x0000000140B31BB0
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180

// 0x0000000140B4DF90
void sub_0000000140B4DF90(Request_140B4DF90* pRequest, void* pUnused, void* pOverlapped)
{
    int nError;
    {
        unsigned int nTransferred = 0;
        nError = sub_0000000140B5E980(pRequest->pOwner->pHandle, pOverlapped, &nTransferred);
        if (!nError && nTransferred < pRequest->nExpected)
            nError = 3;
    }
    void (*pfnDone)(void*, unsigned char) = pRequest->pfnDone;
    if (pfnDone)
        pfnDone(pRequest->pContext, sub_0000000140B31BB0(nError));
    Owner_140B4DF90* pOwner = pRequest->pOwner;
    AcquireSRWLockExclusive(&pOwner->tLock);
    sub_0000000140BC8180(pOwner->aPool, reinterpret_cast<char*>(pRequest));
    ReleaseSRWLockExclusive(&pOwner->tLock);
}
