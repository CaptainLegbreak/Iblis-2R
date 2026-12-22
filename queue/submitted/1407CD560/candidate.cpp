extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
union _LARGE_INTEGER { struct { unsigned long LowPart; long HighPart; }; long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38
extern unsigned long long g_0000000141E2A188;   // 0x0000000141E2A188
extern float g_00000001419F6D2C;   // 0x00000001419F6D2C
extern float g_00000001419F6B74;   // 0x00000001419F6B74
extern unsigned long long g_0000000141EFA878;   // 0x0000000141EFA878
extern const float g_00000001418222BC;   // 0x00000001418222BC

// Inlined across files (LTCG).
inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

// Measures the time since the last frame in seconds (at least a millisecond), scales it, and adds the scaled time
// in nanoseconds to the running clock.
// 0x00000001407CD560
void sub_00000001407CD560(float fScale)
{
    // non-original: held in a one-member struct, which gives the original's register choice
    struct Holder_nNow { unsigned long long value; };
    Holder_nNow t_nNow;
    t_nNow.value = TIME_GetNanoseconds();
    long long nElapsedMs = (long long)(t_nNow.value - g_0000000141E2A188) / 1000000;
    g_0000000141E2A188 = t_nNow.value;
    // non-original: held in a one-member struct, which gives the original's register choice
    struct Holder_fDelta { float value; };
    Holder_fDelta t_fDelta;
    t_fDelta.value = (float)nElapsedMs * g_00000001418222BC; float& fDelta = t_fDelta.value;
    fDelta = fDelta > g_00000001418222BC ? fDelta : g_00000001418222BC;
    // non-original: compiler barrier, keeps the original order of the statements around it
    _ReadWriteBarrier();
    g_00000001419F6D2C = fDelta;
    g_00000001419F6B74 = fDelta * fScale;
    g_0000000141EFA878 += (long long)(g_00000001419F6B74 * 1000000000.0f);
}
