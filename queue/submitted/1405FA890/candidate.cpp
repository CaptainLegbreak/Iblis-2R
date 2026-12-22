union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38
extern float g_0000000141992594;   // 0x0000000141992594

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

struct Blink_1405FA890
{
    char unk0x00[0x38];
    float fValue;                           // 0x38
    float fShown;                           // 0x3C
    bool bStopped;                          // 0x40
    unsigned long long nStart;              // 0x48

    void Update(const bool* pRestart, void* pUnused);
};

// Restarts the timer when asked; otherwise, within the first half second, toggles the value between zero and the
// shown value (or the default when the shown value is at most 0.05).
// 0x00000001405FA890
void Blink_1405FA890::Update(const bool* pRestart, void* pUnused)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [&]() -> void
    {
        if (*pRestart)
        {
            const unsigned long long nNow = TIME_GetNanoseconds();
            bStopped = false;
            nStart = nNow;
            return;
        }
        if (bStopped)
            return;
        const long long nElapsed = (long long)(TIME_GetNanoseconds() - nStart);
        const float fSeconds = (float)((double)nElapsed / 1000000000.0);
        if (0.5f > fSeconds)
        {
            if (fValue > 0.0f)
                fValue = 0.0f;
            else
            {
                fValue = fShown;
                if (0.05f >= fShown)
                    fValue = g_0000000141992594;
            }
        }
    }();
}
