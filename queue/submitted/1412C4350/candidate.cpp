struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct Lock_1412C4350
{
    _RTL_SRWLOCK* pLock;
    Lock_1412C4350(void** p) : pLock(reinterpret_cast<_RTL_SRWLOCK*>(p)) { AcquireSRWLockExclusive(pLock); }
    ~Lock_1412C4350() { ReleaseSRWLockExclusive(pLock); }
};
struct Queue_1346940;
struct Stream_1412C4350
{
    char pad000[0x30];
    char aQueue[0x2B0 - 0x30];              // 0x030
    bool bFlush;                            // 0x2B0
    bool bStopped;                          // 0x2B1
    char pad2B2[0x2B8 - 0x2B2];
    void* pLock;                            // 0x2B8

    bool IsStopped()
    {
        AcquireSRWLockExclusive((_RTL_SRWLOCK*)&pLock); bool b = bStopped; ReleaseSRWLockExclusive((_RTL_SRWLOCK*)&pLock); return b;
    }
};
bool sub_00000001412BFC50(Queue_1346940* pQueue, unsigned long long* pItem);   // 0x00000001412BFC50
void sub_00000001412BECC0(Stream_1412C4350* pStream, int nStatus, void* pContext);   // 0x00000001412BECC0
struct Task_1412C4350
{
    void* pVtbl;                            // 0x00
    Stream_1412C4350* pStream;                   // 0x08
    void* pContext;                         // 0x10
};
inline void Drain_1412C4350(Stream_1412C4350* pStream)
{
    unsigned long long nItem;
    while (sub_00000001412BFC50(reinterpret_cast<Queue_1346940*>(pStream->aQueue), &nItem))
    {
    }
}

// Closes the stream and empties its queue, unless it has stopped for good.
// 0x00000001412C4350
void sub_00000001412C4350(Task_1412C4350* pTask)
{
    Stream_1412C4350* pStream = pTask->pStream;
    if (!pStream->IsStopped() || pTask->pStream->bFlush)
    {
        sub_00000001412BECC0(pStream, 0, pTask->pContext);
        Drain_1412C4350(pStream);
    }
}
