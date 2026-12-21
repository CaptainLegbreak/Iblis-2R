extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);

struct LockGuard_140B3FB40
{
    void* pLock;

    explicit LockGuard_140B3FB40(void* pNewLock) : pLock(pNewLock)
    {
        AcquireSRWLockExclusive(pLock);
    }

    ~LockGuard_140B3FB40()
    {
        ReleaseSRWLockExclusive(pLock);
    }
};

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
    void (*pfnCallback)(void* pUser, unsigned char nGroup);   // 0x08
    void* pUser;                             // 0x10
};

int sub_0000000140B616D0(void* pTable, void* pKey, int* pOut, int nFlags);   // 0x0000000140B616D0
namespace
{
// The verified group mapping, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x0000000140B31BB0
__declspec(noinline) unsigned char sub_0000000140B31BB0(unsigned int nGroup)
{
    switch (nGroup)
    {
    case 0:
        return 0;
    case 2:
        return 6;
    case 3:
        return 7;
    case 4:
    case 10:
        return 3;
    case 5:
        return 5;
    case 7:
        return 10;
    case 9:
        return 11;
    case 12:
        return 9;
    case 13:
        return 15;
    case 15:
        return 2;
    case 21:
        return 12;
    case 11:
        return 16;
    case 23:
        return 18;
    default:
        return 1;
    }
}
}
void sub_0000000140BC8180(void* pList, Request_140B3FB40* pRequest);   // 0x0000000140BC8180

// Finishes a request: looks up its result, reports its group to the callback, then returns the request to its
// owner's pending list under the lock.
// 0x0000000140B3FB40
void sub_0000000140B3FB40(Request_140B3FB40* pRequest, void* pUnused, void* pKey)
{
    {
        int nOut = 0;
        int nResult = sub_0000000140B616D0(pRequest->pOwner->pContext + 0xF0, pKey, &nOut, 0);
        if (pRequest->pfnCallback)
            pRequest->pfnCallback(pRequest->pUser, sub_0000000140B31BB0(nResult));
    }
    Owner_140B3FB40* pOwner = pRequest->pOwner;
    LockGuard_140B3FB40 tGuard(pOwner->tLock);
    sub_0000000140BC8180(pOwner->tPending, pRequest);
}
