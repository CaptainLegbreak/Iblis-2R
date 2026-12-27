// Finishes a request: looks up its result group (3 when fewer bytes than expected came), reports it to the callback, then returns the request to its owner's list under the lock.
struct _RTL_SRWLOCK_140AD4030 { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK_140AD4030* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK_140AD4030* pLock);

struct LockGuard_140AD4030
{
    _RTL_SRWLOCK_140AD4030* pLock;

    explicit LockGuard_140AD4030(_RTL_SRWLOCK_140AD4030* pNewLock) : pLock(pNewLock)
    {
        AcquireSRWLockExclusive(pLock);
    }

    ~LockGuard_140AD4030()
    {
        ReleaseSRWLockExclusive(pLock);
    }
};

void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0

struct Queue_140AD4030
{
    char aList[0x98];                       // 0x00
    _RTL_SRWLOCK_140AD4030 tLock;           // 0x98

    void Add(void* pItem)
    {
        LockGuard_140AD4030 tGuard(&tLock);
        sub_0000000140B4DDE0(aList, (char*)pItem);
    }
};

struct Owner_140AD4030
{
    char aUnk00[0x10];
    Queue_140AD4030 tFinished;              // 0x10
    char aUnkB0[0x20];
    void* pSource;                          // 0xD0
};

struct Request_140AD4030
{
    Owner_140AD4030* pOwner;                // 0x00
    char aUnk08[0x10];
    unsigned long long nExpected;           // 0x18
    void (*pfnCallback)(void* pContext, unsigned char nGroup);   // 0x20
    void* pContext;                         // 0x28
};

int sub_0000000140AE4A20(void* pSource, void* pKey, int* pResult);   // 0x0000000140AE4A20
namespace
{
// The verified group mapping, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x0000000140AB7BF0
__declspec(noinline) unsigned char sub_0000000140AB7BF0(unsigned int nGroup)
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

// 0x0000000140AD4030
void sub_0000000140AD4030(Request_140AD4030* pRequest, int nUnused, void* pKey)
{
    {
        int nResult = 0;
        int nGroup = sub_0000000140AE4A20(pRequest->pOwner->pSource, pKey, &nResult);
        if (nGroup == 0 && (unsigned int)nResult < pRequest->nExpected)
            nGroup = 3;
        void (*pfnCallback)(void*, unsigned char) = pRequest->pfnCallback;
        if (pfnCallback)
            pfnCallback(pRequest->pContext, sub_0000000140AB7BF0(nGroup));
    }
    pRequest->pOwner->tFinished.Add(pRequest);
}
