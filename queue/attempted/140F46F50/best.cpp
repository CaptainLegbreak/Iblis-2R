// A pool's destructor: spins (pause, then a timed pause, then yielding, then sleeping) until all 16 of its slots
// are back, then destroys the 16 slot objects and the lock.
#include <windows.h>

extern "C" unsigned __int64 __rdtsc();
#pragma intrinsic(__rdtsc)
extern "C" void _mm_pause();
#pragma intrinsic(_mm_pause)

extern unsigned int g_0000000141DEA100;   // 0x0000000141DEA100

struct Slot_140F46F50
{
    Slot_140F46F50();
    virtual ~Slot_140F46F50();   // 0x0000000140F48210
    char unk0x08[0xB8 - 0x08];
};

struct Lock_140F46F50
{
    CRITICAL_SECTION tSection;

    ~Lock_140F46F50() { DeleteCriticalSection(&tSection); }
    void Enter() { EnterCriticalSection(&tSection); }
    void Leave() { LeaveCriticalSection(&tSection); }
};

inline long long Elapsed_140F46F50(unsigned long long nStart)
{
    long long nElapsed = __rdtsc() - g_0000000141DEA100 - nStart;
    if (nElapsed < 1)
        nElapsed = 1;
    return nElapsed;
}

inline void Backoff_140F46F50(unsigned int& nCounter)
{
    const unsigned int nTry = nCounter++;
    if (nTry < 8)
    {
        _mm_pause();
    }
    else if (nTry < 16)
    {
        const unsigned long long nWait = nTry * 80;
        const unsigned long long nStart = __rdtsc();
        for (;;)
        {
            if ((unsigned long long)Elapsed_140F46F50(nStart) >= nWait)
                break;
            _mm_pause();
        }
    }
    else if (nTry < 48)
    {
        SwitchToThread();
    }
    else
    {
        Sleep(0);
    }
}

struct Pool_140F46F50
{
    void* pVtbl;                            // 0x00
    Lock_140F46F50 tLock;                   // 0x08
    int nFree;                              // 0x30
    char unk0x34[0x48 - 0x34];
    Slot_140F46F50 aSlots[16];              // 0x48

    int GetFree()
    {
        tLock.Enter();
        int n = nFree;
        tLock.Leave();
        return n;
    }

    ~Pool_140F46F50();
};

// 0x0000000140F46F50
Pool_140F46F50::~Pool_140F46F50()
{
    unsigned int nTry = 0;
    while (GetFree() != 16)
        Backoff_140F46F50(nTry);
}
