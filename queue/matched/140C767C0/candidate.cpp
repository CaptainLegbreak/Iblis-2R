union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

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

struct Object_0000000140C772C0;
void sub_0000000140C772C0(Object_0000000140C772C0* pThis, float fValue);   // 0x0000000140C772C0
struct Panel_140C76E60;
void sub_0000000140C76E60(Panel_140C76E60* pPanel);   // 0x0000000140C76E60
struct ScrollView_140642B60;
void sub_0000000140642B60(ScrollView_140642B60* pView);   // 0x0000000140642B60
extern bool g_0000000141E69BDE;   // 0x0000000141E69BDE

struct ScrollView_140642B60
{
    char pad000[0xF8];
    int nFirstFrame;                        // 0x0F8
    int nLastFrame;                         // 0x0FC
    unsigned long long nStartTime;          // 0x100
    float fFrameRate;                       // 0x108
};

// Advances the frame animation from the time since it started (unless updates are frozen), finishing it once it
// reaches the end; then runs the base update.
// 0x0000000140C767C0
void sub_0000000140C767C0(ScrollView_140642B60* pThis)
{
    if (!g_0000000141E69BDE)
    {
        unsigned long long nElapsed = TIME_GetNanoseconds() - pThis->nStartTime;
        int nFrame = (int)((float)nElapsed * pThis->fFrameRate / 1000000000.0f);
        float fProgress = (float)nFrame / (float)(pThis->nLastFrame - pThis->nFirstFrame);
        sub_0000000140C772C0(reinterpret_cast<Object_0000000140C772C0*>(pThis), fProgress);
        if (fProgress >= 1.0f)
            sub_0000000140C76E60(reinterpret_cast<Panel_140C76E60*>(pThis));
    }
    sub_0000000140642B60(pThis);
}
