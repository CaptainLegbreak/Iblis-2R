// Finishes a request: looks up its result group, reports it to the callback, then returns the request to its owner's list under the lock.
struct _RTL_SRWLOCK_140B4E030 { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK_140B4E030* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK_140B4E030* pLock);

struct LockGuard_140B4E030
{
    _RTL_SRWLOCK_140B4E030* pLock;

    explicit LockGuard_140B4E030(_RTL_SRWLOCK_140B4E030* pNewLock) : pLock(pNewLock)
    {
        AcquireSRWLockExclusive(pLock);
    }

    ~LockGuard_140B4E030()
    {
        ReleaseSRWLockExclusive(pLock);
    }
};

struct Owner_140B4E030
{
    char aUnk00[0x10];
    char aList10[0x98];                     // 0x10
    _RTL_SRWLOCK_140B4E030 tLock;           // 0xA8
    char aUnkB0[0x20];
    void* pSource;                          // 0xD0
};

struct Request_140B4E030
{
    Owner_140B4E030* pOwner;                // 0x00
    char aUnk08[0x18];
    void (*pfnCallback)(void* pContext, unsigned char nGroup);   // 0x20
    void* pContext;                         // 0x28
};

int sub_0000000140B5E980(void* pSource, void* pKey, int* pResult);   // 0x0000000140B5E980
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
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180

// 0x0000000140B4E030
void sub_0000000140B4E030(Request_140B4E030* pRequest, int nUnused, void* pKey)
{
    {
        int nResult = 0;
        int nGroup = sub_0000000140B5E980(pRequest->pOwner->pSource, pKey, &nResult);
        void (*pfnCallback)(void*, unsigned char) = pRequest->pfnCallback;
        if (pfnCallback)
            pfnCallback(pRequest->pContext, sub_0000000140B31BB0(nGroup));
    }
    Owner_140B4E030* pOwner = pRequest->pOwner;
    LockGuard_140B4E030 tGuard(&pOwner->tLock);
    sub_0000000140BC8180(pOwner->aList10, (char*)pRequest);
}
