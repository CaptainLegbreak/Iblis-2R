union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38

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

struct Object_0000000140CFA0E0;
void sub_0000000140CFA0E0(Object_0000000140CFA0E0* pThis, float fValue);   // 0x0000000140CFA0E0
struct Panel_140CF9C10;
void sub_0000000140CF9C10(Panel_140CF9C10* pPanel);   // 0x0000000140CF9C10
struct ScrollView_1406B2320;
void sub_00000001406B2320(ScrollView_1406B2320* pView);   // 0x00000001406B2320
extern bool g_0000000141F58E4E;   // 0x0000000141F58E4E

struct ScrollView_1406B2320
{
    char pad000[0xF8];
    int nFirstFrame;                        // 0x0F8
    int nLastFrame;                         // 0x0FC
    unsigned long long nStartTime;          // 0x100
    float fFrameRate;                       // 0x108
};

// Advances the frame animation from the time since it started (unless updates are frozen), finishing it once it
// reaches the end; then runs the base update.
// 0x0000000140CF9570
void sub_0000000140CF9570(ScrollView_1406B2320* pThis)
{
    if (!g_0000000141F58E4E)
    {
        unsigned long long nElapsed = TIME_GetNanoseconds() - pThis->nStartTime;
        int nFrame = (int)((float)nElapsed * pThis->fFrameRate / 1000000000.0f);
        float fProgress = (float)nFrame / (float)(pThis->nLastFrame - pThis->nFirstFrame);
        sub_0000000140CFA0E0(reinterpret_cast<Object_0000000140CFA0E0*>(pThis), fProgress);
        if (fProgress >= 1.0f)
            sub_0000000140CF9C10(reinterpret_cast<Panel_140CF9C10*>(pThis));
    }
    sub_00000001406B2320(pThis);
}
