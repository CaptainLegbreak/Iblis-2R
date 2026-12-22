#include <intrin.h>

// The cost of reading the time stamp counter, in cycles.
extern unsigned int g_0000000141DEA100;   // 0x0000000141DEA100
extern "C" __declspec(dllimport) int SwitchToThread();
extern "C" __declspec(dllimport) void Sleep(unsigned long nMilliseconds);

// The cycles since nStart, at least one.
__forceinline long long Elapsed_1407F3760(unsigned long long nStart)
{
    long long nElapsed = (long long)(__rdtsc() - g_0000000141DEA100 - nStart);
    long long nLeast = 1;
    if (nElapsed >= nLeast)
        nLeast = nElapsed;
    return nLeast;
}

// Waits a little longer on every failed attempt: a pause, a timed spin, the rest of the time slice, a sleep.
__forceinline void Backoff_1407F3760(int& nAttempts)
{
    int nAttempt = nAttempts++;
    if ((unsigned int)nAttempt < 8)
        _mm_pause();
    else if ((unsigned int)nAttempt < 16)
    {
        unsigned int nCycles = nAttempt * 80;
        unsigned long long nStart = __rdtsc();
        while ((unsigned long long)Elapsed_1407F3760(nStart) < nCycles)
            _mm_pause();
    }
    else if ((unsigned int)nAttempt < 48)
        SwitchToThread();
    else
        Sleep(0);
}

// A reader-writer lock: the number of readers, and the top bit while a writer holds it.
struct ReadWriteLock_1407F3760
{
    long volatile nState;

    __forceinline bool TryLockRead()
    {
        long nReaders = nState & 0x7FFFFFFF;
        if (_InterlockedCompareExchange(&nState, nReaders + 1, nReaders) != nReaders)
            return false;
        _mm_mfence();
        return true;
    }
    __forceinline void LockRead()
    {
        if (TryLockRead())
            return;
        LockReadSlow();
    }
    __forceinline void LockReadSlow()
    {
        long nReaders = nState & 0x7FFFFFFF;
        int nAttempt = 0;
        if (_InterlockedCompareExchange(&nState, nReaders + 1, nReaders) == nReaders)
            _mm_mfence();
        else
        {
            do
                Backoff_1407F3760(nAttempt);
            while (!TryLockRead());
        }
    }
};

struct ReadGuard_1407F3760
{
    ReadWriteLock_1407F3760* pLock;

    ReadGuard_1407F3760(ReadWriteLock_1407F3760* pTheLock);
};

// 0x00000001407F3760
ReadGuard_1407F3760::ReadGuard_1407F3760(ReadWriteLock_1407F3760* pTheLock)
    : pLock(pTheLock)
{
    pLock->LockRead();
}
