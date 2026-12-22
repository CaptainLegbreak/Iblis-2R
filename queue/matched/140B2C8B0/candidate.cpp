extern "C" void _mm_pause(void);
#pragma intrinsic(_mm_pause)
extern "C" __int64 _InterlockedCompareExchange64(__int64 volatile* pTarget, __int64 nExchange, __int64 nComparand);
#pragma intrinsic(_InterlockedCompareExchange64)
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct ThreadLock_140B2C8B0
{
    __int64 volatile nOwner;                // 0x00: owning thread id + 1, 0 when free
};

// Takes the lock if it is free.
inline bool TryAcquire(ThreadLock_140B2C8B0* pLock, __int64 nId)
{
    if (_InterlockedCompareExchange64(&pLock->nOwner, nId, 0) == 0)
        return true;
    return false;
}

// Takes the lock for this thread, spinning (and sleeping every so often) while another thread holds it.
// Returns the lock, or null when this thread already holds it.
// 0x0000000140B2C8B0
ThreadLock_140B2C8B0* sub_0000000140B2C8B0(ThreadLock_140B2C8B0* pLock)
{
    __int64 nId = (unsigned long long)GetCurrentThreadId() + 1;
    __int64 nPrevious = _InterlockedCompareExchange64(&pLock->nOwner, nId, 0);
    if (nPrevious != 0)
    {
        if (nPrevious == nId)
            return 0;
        int nSpins = 1000;
        while (!TryAcquire(pLock, nId))
        {
            if (--nSpins <= 0)
            {
                Sleep(0);
                nSpins += 100000;
            }
            _mm_pause();
        }
    }
    return pLock;
}
