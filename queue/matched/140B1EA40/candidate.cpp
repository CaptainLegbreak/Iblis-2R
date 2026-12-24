union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

extern long long g_0000000142533678;    // 0x0000000142533678
extern bool g_0000000142533680;         // 0x0000000142533680

struct Time_140B1E7C0
{
    long long nSeconds;
    int nMicroseconds;
};

struct Timers_140B1E7C0
{
    char aPad0[0xB50];
    long long nB50;                     // 0xB50
    long long nB58;                     // 0xB58
    char aPadB60[0xB6C - 0xB60];
    unsigned int nFlagsB6C;             // 0xB6C
    char aPadB70[0xBB8 - 0xB70];
    Time_140B1E7C0 tStart10;            // 0xBB8
    char aPadBC8[0xBF8 - 0xBC8];
    Time_140B1E7C0 tBF8;                // 0xBF8
    char aPadC08[0xC10 - 0xC08];
    Time_140B1E7C0 tC10;                // 0xC10
    char aPadC20[0xCB8 - 0xC20];
    int nCB8;                           // 0xCB8
    char aPadCBC[0xCBD - 0xCBC];
    bool bCounted7;                     // 0xCBD
};

void sub_0000000140B1EB20(Timers_140B1E7C0* pTimers, Time_140B1E7C0 tNow);   // 0x0000000140B1EB20

// Clears the counter at 0xCB8 and reads the clock; the clear sits in both branches, which is how the original orders it.
static __forceinline Time_140B1E7C0 ResetAndNow_140B1EA40(Timers_140B1E7C0* pTimers)
{
    Time_140B1E7C0 tNow;
    if (g_0000000142533680)
    {
        pTimers->nCB8 = 0;
        _LARGE_INTEGER li;
        QueryPerformanceCounter(&li);
        tNow.nSeconds = li.QuadPart / g_0000000142533678;
        tNow.nMicroseconds = (int)(li.QuadPart % g_0000000142533678 * 1000000 / g_0000000142533678);
    }
    else
    {
        pTimers->nCB8 = 0;
        unsigned long nTicks = GetTickCount();
        tNow.nSeconds = nTicks / 1000;
        tNow.nMicroseconds = (nTicks % 1000) * 1000;
    }

    return tNow;
}

// Resets the timers to the current time and starts them again.
// 0x0000000140B1EA40
void sub_0000000140B1EA40(Timers_140B1E7C0* pTimers)
{
    const Time_140B1E7C0 tNow = ResetAndNow_140B1EA40(pTimers);
    pTimers->nFlagsB6C &= 0x90;
    pTimers->tStart10 = tNow;
    pTimers->bCounted7 = false;
    pTimers->tBF8 = tNow;
    pTimers->nB50 = 0;
    pTimers->tC10 = tNow;
    pTimers->nB58 = 0;
    sub_0000000140B1EB20(pTimers, tNow);
}
