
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

extern int g_0000000141EDE584;              // 0x0000000141EDE584: the current frame
extern int g_0000000141D70660;              // 0x0000000141D70660: the frame the step was measured in
extern long long g_0000000141D70668;        // 0x0000000141D70668: the time of that frame, in ns
extern long long g_0000000141D70670;        // 0x0000000141D70670: the step, in ns (at most 0.1 s)

struct Ease_1401B7120;
float sub_00000001401B7120(Ease_1401B7120* self);   // 0x00000001401B7120

// A tween: its easing, what it does at the end, its range, its progress and its value.
struct Tween_1401B71D0
{
    int nEasing;                            // 0x00
    int nLoop;                              // 0x04
    float fFrom;                            // 0x08
    float fTo;                              // 0x0C
    long long nCurrent;                     // 0x10
    long long nTotal;                       // 0x18
    int nFrame;                             // 0x20
    float fValue;                           // 0x24
};

void sub_00000001401B7350(Tween_1401B71D0* pTween, bool bReverse);   // 0x00000001401B7350

// Advances a tween by this frame's step once a frame and sets its value; at the end it repeats, or turns round.
// 0x00000001401B71D0
void sub_00000001401B71D0(Tween_1401B71D0* pTween)
{
    int nFrame = g_0000000141EDE584;
    long long nStep = g_0000000141D70670;
    if (g_0000000141D70660 != nFrame)
    {
        g_0000000141D70660 = nFrame;
        long long nNow = TIME_GetNanoseconds();
        nStep = nNow - g_0000000141D70668;
        g_0000000141D70668 = nNow;
        if (nStep > 100000000)
            nStep = 100000000;
        g_0000000141D70670 = nStep;
    }

    if (pTween->nFrame == nFrame || !pTween->nTotal)
        return;

    pTween->nCurrent += nStep;
    pTween->nFrame = nFrame;
    float fRatio = sub_00000001401B7120((Ease_1401B7120*)pTween);
    const float* pMax = pTween->fTo > pTween->fFrom ? &pTween->fTo : &pTween->fFrom;
    const float* pMin = pTween->fFrom > pTween->fTo ? &pTween->fTo : &pTween->fFrom;
    float fValue = (1.0f - fRatio) * pTween->fFrom + pTween->fTo * fRatio;
    float fClamped;
    if (*pMin > fValue)
        fClamped = *pMin;
    else
    {
        // non-original: a volatile-qualified selected read keeps the original's pointer-selected load
        const volatile float* pSelected = fValue > *pMax ? pMax : &fValue;
        fClamped = *pSelected;
    }
    pTween->fValue = fClamped;
    if (fRatio != 1.0f)
        return;

    switch (pTween->nLoop)
    {
    case 1:
        pTween->nCurrent = 0;
        break;
    case 2:
        sub_00000001401B71D0(pTween);
        sub_00000001401B7350(pTween, false);
        break;
    case 3:
        sub_00000001401B71D0(pTween);
        sub_00000001401B7350(pTween, true);
        break;
    }
}
