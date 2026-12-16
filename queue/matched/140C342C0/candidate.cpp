union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* pCount);

typedef long long (*sub_0000000141D1CA38_Fn)();
extern sub_0000000141D1CA38_Fn g_0000000141D1CA38;   // 0x0000000141D1CA38

// The steady clock's current time in nanoseconds.
inline long long Now()
{
    _LARGE_INTEGER count;
    QueryPerformanceCounter(&count);
    unsigned long long nCount = count.QuadPart;
    unsigned long long nFrequency = static_cast<unsigned long long>(g_0000000141D1CA38());
    return nCount / nFrequency * 1000000000 + nCount % nFrequency * 1000000000 / nFrequency;
}

struct Source_140C342C0
{
    char unk0x00[0x104];
    unsigned int nPendingSeconds;           // 0x104
};

struct Target_140C342C0
{
    char unk0x00[0xEBB0];
    long long nStart;                       // 0xEBB0, nanoseconds
    long long nDuration;                    // 0xEBB8, nanoseconds
};

// Starts a timer on the target for the pending number of seconds, then clears the pending count.
// 0x0000000140C342C0
void sub_0000000140C342C0(Source_140C342C0* pSource, Target_140C342C0* pTarget)
{
    if (pSource->nPendingSeconds > 0)
    {
        pTarget->nStart = Now();
        pTarget->nDuration = (unsigned long long)pSource->nPendingSeconds * 1000000000;
        pSource->nPendingSeconds = 0;
    }
}
