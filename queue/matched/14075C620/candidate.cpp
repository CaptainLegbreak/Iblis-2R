extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
union _LARGE_INTEGER { struct { unsigned long LowPart; long HighPart; }; long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860
extern unsigned long long g_0000000141D3AED8;   // 0x0000000141D3AED8
extern float g_0000000141ACCF44;   // 0x0000000141ACCF44
extern float g_0000000141ACC14C;   // 0x0000000141ACC14C
extern unsigned long long g_0000000141E0B608;   // 0x0000000141E0B608
extern const float g_00000001417355FC;   // 0x00000001417355FC

// Inlined across files (LTCG).
inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141C2D860();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

// Measures the time since the last frame in seconds (at least a millisecond), scales it, and adds the scaled time
// in nanoseconds to the running clock.
// 0x000000014075C620
void sub_000000014075C620(float fScale)
{
    // non-original: held in a one-member struct, which gives the original's register choice
    struct Holder_nNow { unsigned long long value; };
    Holder_nNow t_nNow;
    t_nNow.value = TIME_GetNanoseconds();
    long long nElapsedMs = (long long)(t_nNow.value - g_0000000141D3AED8) / 1000000;
    g_0000000141D3AED8 = t_nNow.value;
    // non-original: held in a one-member struct, which gives the original's register choice
    struct Holder_fDelta { float value; };
    Holder_fDelta t_fDelta;
    t_fDelta.value = (float)nElapsedMs * g_00000001417355FC; float& fDelta = t_fDelta.value;
    fDelta = fDelta > g_00000001417355FC ? fDelta : g_00000001417355FC;
    // non-original: compiler barrier, keeps the original order of the statements around it
    _ReadWriteBarrier();
    g_0000000141ACCF44 = fDelta;
    g_0000000141ACC14C = fDelta * fScale;
    g_0000000141E0B608 += (long long)(g_0000000141ACC14C * 1000000000.0f);
}
