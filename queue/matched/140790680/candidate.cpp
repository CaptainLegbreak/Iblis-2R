struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockShared(_RTL_SRWLOCK* pLock);

struct SharedLockGuard_140790680
{
    _RTL_SRWLOCK* pLock;
    SharedLockGuard_140790680(_RTL_SRWLOCK* pNewLock) : pLock(pNewLock) { AcquireSRWLockShared(pLock); }
    ~SharedLockGuard_140790680() { ReleaseSRWLockShared(pLock); }
};

typedef void (*Callback_140790680)(void* pContext, void* pArg, int nArg);

struct Listener_140790680
{
    Callback_140790680 pfnCallback;         // 0x00
    void* pContext;                         // 0x08
};

struct Dispatcher_140790680
{
    unsigned char pad00[0x40];
    _RTL_SRWLOCK tLock;                     // 0x40
    Listener_140790680* pListeners;         // 0x48
    unsigned int nListeners;                // 0x50
};

// Calls every registered listener with the two arguments while holding the lock shared.
// 0x0000000140790680
void sub_0000000140790680(Dispatcher_140790680* pThis, void* pArg, int nArg)
{
    SharedLockGuard_140790680 tGuard(&pThis->tLock);
    for (unsigned int i = 0; i < pThis->nListeners; i++)
    {
        Listener_140790680* pListener = &pThis->pListeners[i];
        pListener->pfnCallback(pListener->pContext, pArg, nArg);
    }
}
