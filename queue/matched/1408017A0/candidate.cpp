struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockShared(_RTL_SRWLOCK* pLock);

struct SharedLockGuard_1408017A0
{
    _RTL_SRWLOCK* pLock;
    SharedLockGuard_1408017A0(_RTL_SRWLOCK* pNewLock) : pLock(pNewLock) { AcquireSRWLockShared(pLock); }
    ~SharedLockGuard_1408017A0() { ReleaseSRWLockShared(pLock); }
};

typedef void (*Callback_1408017A0)(void* pContext, void* pArg, int nArg);

struct Listener_1408017A0
{
    Callback_1408017A0 pfnCallback;         // 0x00
    void* pContext;                         // 0x08
};

struct Dispatcher_1408017A0
{
    unsigned char pad00[0x40];
    _RTL_SRWLOCK tLock;                     // 0x40
    Listener_1408017A0* pListeners;         // 0x48
    unsigned int nListeners;                // 0x50
};

// Calls every registered listener with the two arguments while holding the lock shared.
// 0x00000001408017A0
void sub_00000001408017A0(Dispatcher_1408017A0* pThis, void* pArg, int nArg)
{
    SharedLockGuard_1408017A0 tGuard(&pThis->tLock);
    for (unsigned int i = 0; i < pThis->nListeners; i++)
    {
        Listener_1408017A0* pListener = &pThis->pListeners[i];
        pListener->pfnCallback(pListener->pContext, pArg, nArg);
    }
}
