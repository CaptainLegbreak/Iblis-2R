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
    const unsigned long long nWhole = nCounter / nFrequency; const unsigned long long nPart = nCounter % nFrequency; return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

extern int g_0000000141DEF188;   // 0x0000000141DEF188
extern int g_0000000141C81450;   // 0x0000000141C81450
extern long long g_0000000141C81458;   // 0x0000000141C81458
extern long long g_0000000141C81460;   // 0x0000000141C81460

struct Ease_1401796B0
{
    int mode;
    char unknown[0xC];
    long long current, total;
};
template <class T> inline const T& Clamp(const T& tValue, const T& tLow, const T& tHigh)
{
    return tValue < tLow ? tLow : tHigh < tValue ? tHigh : tValue;
}
namespace
{
// Its body is here because the link knew that it writes nothing.
// 0x00000001401796B0
__declspec(noinline) float sub_00000001401796B0(Ease_1401796B0* self)
{
    const float ratio = (float)self->current / (float)self->total;
    const float value = Clamp(ratio, 0.0f, 1.0f);
    const float inverse = 1.0f - value;
    float result = 0.0f;
    switch (self->mode)
    {
    case 0:
        result = value;
        break;
    case 1:
        result = value * value;
        break;
    case 2:
        result = value * value * value;
        break;
    case 3:
        result = 1.0f - inverse * inverse;
        break;
    case 4:
        result = 1.0f - inverse * inverse * inverse;
        break;
    }
    return result;
}
}

// A tween: its easing, what it does at the end, its range, its progress and its value.
struct Tween_140179760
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

void sub_00000001401798E0(Tween_140179760* pTween, bool bReverse);   // 0x00000001401798E0

template <class T> inline const T& Min(const T& a, const T& b) { return a > b ? b : a; }
template <class T> inline const T& Max(const T& a, const T& b) { return !(b > a) ? a : b; }
// Puts a tween at the value its progress stands for and returns the eased progress.
inline float TWEEN_UpdateValue(Tween_140179760* pTween)
{
    const float fRatio = sub_00000001401796B0((Ease_1401796B0*)pTween);
    pTween->fValue = Clamp((1.0f - fRatio) * pTween->fFrom + pTween->fTo * fRatio, Min(pTween->fFrom, pTween->fTo), Max(pTween->fFrom, pTween->fTo));
    return fRatio;
}

// A time in nanoseconds, in a type of its own as in <chrono>.
struct Ns
{
    long long v;
};
// Advances a tween by this frame's step once a frame and sets its value; at the end it repeats, or turns round.
// 0x0000000140179760
void sub_0000000140179760(Tween_140179760* pTween)
{
    const int nFrame = g_0000000141DEF188;
    Ns tStep = { g_0000000141C81460 };
    if (g_0000000141C81450 != nFrame)
    {
        g_0000000141C81450 = nFrame;
        const Ns tNow = { (long long)TIME_GetNanoseconds() };
        tStep.v = tNow.v - g_0000000141C81458;
        if (tStep.v > 100000000)
            tStep.v = 100000000;
        g_0000000141C81458 = tNow.v;
        g_0000000141C81460 = tStep.v;
    }
    if (pTween->nFrame == nFrame || !pTween->nTotal)
        return;

    pTween->nCurrent += tStep.v;
    pTween->nFrame = nFrame;
    if (TWEEN_UpdateValue(pTween) != 1.0f)
        return;

    switch (pTween->nLoop)
    {
    case 1:
        pTween->nCurrent = 0;
        break;
    case 2:
        sub_0000000140179760(pTween);
        sub_00000001401798E0(pTween, false);
        break;
    case 3:
        sub_0000000140179760(pTween);
        sub_00000001401798E0(pTween, true);
        break;
    }
}
