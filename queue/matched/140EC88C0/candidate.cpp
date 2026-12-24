#include <intrin.h>

// The cost of reading the time stamp counter, in cycles.
extern unsigned int g_0000000141CFAEF0;   // 0x0000000141CFAEF0
extern "C" __declspec(dllimport) int SwitchToThread();
extern "C" __declspec(dllimport) void Sleep(unsigned long nMilliseconds);

// The cycles since nStart, at least one.
__forceinline long long Elapsed_140EC88C0(unsigned long long nStart)
{
    long long nElapsed = (long long)(__rdtsc() - g_0000000141CFAEF0 - nStart);
    long long nLeast = 1;
    if (nElapsed >= nLeast)
        nLeast = nElapsed;
    return nLeast;
}

// Waits a little longer on every failed attempt: a pause, a timed spin, the rest of the time slice, a sleep.
__forceinline void Backoff_140EC88C0(int& nAttempts)
{
    int nAttempt = nAttempts++;
    if ((unsigned int)nAttempt < 8)
        _mm_pause();
    else if ((unsigned int)nAttempt < 16)
    {
        unsigned int nCycles = nAttempt * 80;
        unsigned long long nStart = __rdtsc();
        while ((unsigned long long)Elapsed_140EC88C0(nStart) < nCycles)
            _mm_pause();
    }
    else if ((unsigned int)nAttempt < 48)
        SwitchToThread();
    else
        Sleep(0);
}

// A reader-writer lock: the number of readers, and the top bit while a writer holds it.
struct ReadWriteLock_140EC88C0
{
    long volatile nState;

    __forceinline bool TryLockRead()
    {
        long nReaders = nState & 0x7FFFFFFF;
        return _InterlockedCompareExchange(&nState, nReaders + 1, nReaders) == nReaders;
    }
    __forceinline void LockRead()
    {
        if (!TryLockRead())
        {
            long nReaders = nState & 0x7FFFFFFF;
            int nAttempt = 0;
            while (_InterlockedCompareExchange(&nState, nReaders + 1, nReaders) != nReaders)
            {
                Backoff_140EC88C0(nAttempt);
                nReaders = nState & 0x7FFFFFFF;
            }
        }
        _mm_mfence();
    }
};

struct Handle_140EC88C0 { void* p0; void* p8; };
struct Slot_140EC88C0
{
    char aData[0x78];
    Handle_140EC88C0 sub_0000000140EE6D10(int nFirst, int nSecond);   // 0x0000000140EE6D10
};

struct Table_140EC88C0
{
    char unk0x00[0xD0];
    Slot_140EC88C0 aSlots[2];               // 0x0D0
    ReadWriteLock_140EC88C0 tLock;          // 0x1C0
    unsigned int nCurrent;                  // 0x1C4

    Handle_140EC88C0 sub_0000000140EC88C0(int nFirst, int nSecond);
};

// Takes a read lock on the table and returns the handle of the current slot (the handle keeps the lock).
// 0x0000000140EC88C0
Handle_140EC88C0 Table_140EC88C0::sub_0000000140EC88C0(int nFirst, int nSecond)
{
    tLock.LockRead();
    return aSlots[nCurrent].sub_0000000140EE6D10(nFirst, nSecond);
}
