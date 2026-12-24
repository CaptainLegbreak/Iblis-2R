// Whether a query's result is ready. With queued commands the recording thread's state answers, under its own lock;
// otherwise, under the context lock, the device context is asked for the data and a finished query is resolved.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct ScopedLock_1409D0BE0
{
    _RTL_SRWLOCK* pLock;

    __forceinline ScopedLock_1409D0BE0(_RTL_SRWLOCK& tLock) : pLock(&tLock) { AcquireSRWLockExclusive(pLock); }
    __forceinline ~ScopedLock_1409D0BE0() { ReleaseSRWLockExclusive(pLock); }
};

struct Context_1409D0BE0;
struct ContextVtbl_1409D0BE0
{
    void* pSlots[29];
    int (*GetData)(Context_1409D0BE0* pThis, void* pAsync, void* pData, unsigned int nDataSize, unsigned int nFlags);   // 0xE8
};
struct Context_1409D0BE0
{
    ContextVtbl_1409D0BE0* pVtbl;           // 0x00
};

struct Query_1409D0BE0
{
    void* p00;                              // 0x00
    void* pAsync;                           // 0x08
    int nState;                             // 0x10: 1 while pending
};

__forceinline bool Locked(_RTL_SRWLOCK* pLock, Query_1409D0BE0* pQuery)
{
    ScopedLock_1409D0BE0 tLock(*pLock);
    return pQuery->nState != 1;
}
inline bool Locked2(_RTL_SRWLOCK* pLock, Query_1409D0BE0* pQuery)
{
    AcquireSRWLockExclusive(pLock);
    bool b = pQuery->nState != 1;
    ReleaseSRWLockExclusive(pLock);
    return b;
}
struct Side { _RTL_SRWLOCK t; bool Test(Query_1409D0BE0* p) { AcquireSRWLockExclusive(&t); bool b = p->nState != 1; ReleaseSRWLockExclusive(&t); return b; } };
struct System_1409D0BE0
{
    char pad000[0x30];
    _RTL_SRWLOCK tContextLock;              // 0x30
    char pad038[0x48];
    Context_1409D0BE0* pContext;            // 0x80
    char pad088[0x450];
    bool bQueued;                           // 0x4D8
    char pad4D9[0x6F];
    _RTL_SRWLOCK tQueueLock;                // 0x548

    __forceinline Side& tQueueLock2() { return *(Side*)&tQueueLock; }
    void Resolve(Query_1409D0BE0* pQuery);   // 0x00000001409D4430
    bool IsReady(Query_1409D0BE0* pQuery);
};

// 0x00000001409D0BE0
bool System_1409D0BE0::IsReady(Query_1409D0BE0* pQuery)
{
    if (bQueued)
    {
        _RTL_SRWLOCK* pLock = &tQueueLock;
        AcquireSRWLockExclusive(pLock);
        bool bReady = pQuery->nState != 1;
        ReleaseSRWLockExclusive(pLock);
        return bReady;
    }
    unsigned int nData = 0;
    AcquireSRWLockExclusive(&tContextLock);
    if (pContext->pVtbl->GetData(pContext, pQuery->pAsync, &nData, sizeof(nData), 0))
    {
        ReleaseSRWLockExclusive(&tContextLock);
        return false;
    }
    Resolve(pQuery);
    ReleaseSRWLockExclusive(&tContextLock);
    return true;
}
