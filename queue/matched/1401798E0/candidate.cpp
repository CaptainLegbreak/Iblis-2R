#include <math.h>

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

void sub_0000000140179760(Tween_140179760* pTween);   // 0x0000000140179760

// The progress at which an easing gives fValue.
inline float InverseEase(int nEasing, float fValue)
{
    switch (nEasing)
    {
    case 0:
        return 1.0f / fValue;
    case 1:
        return sqrtf(fValue);
    case 2:
        return cbrtf(fValue);
    case 3:
        return 1.0f - sqrtf(1.0f - fValue);
    case 4:
        return 1.0f - cbrtf(1.0f - fValue);
    }
    return 0.0f;
}

template <class T> inline const T& Min(const T& a, const T& b) { return a > b ? b : a; }
template <class T> inline const T& Max(const T& a, const T& b) { return !(b > a) ? a : b; }
inline void Swap(float& a, float& b)
{
    const float t = b;
    b = a;
    a = t;
}

// Puts a tween at the value its progress stands for and returns the eased progress.
inline float TWEEN_UpdateValue(Tween_140179760* pTween)
{
    const float fRatio = sub_00000001401796B0((Ease_1401796B0*)pTween);
    pTween->fValue = Clamp((1.0f - fRatio) * pTween->fFrom + pTween->fTo * fRatio, Min(pTween->fFrom, pTween->fTo), Max(pTween->fFrom, pTween->fTo));
    return fRatio;
}

// Turns a tween round: swaps the ends of its range, with bFlip its easing in for its easing out, and puts its progress
// where the new direction has the value it is at.
// 0x00000001401798E0
void sub_00000001401798E0(Tween_140179760* pTween, bool bFlip)
{
    Swap(pTween->fTo, pTween->fFrom);
    if (pTween->nEasing == 0)
    {
        pTween->nCurrent = pTween->nTotal - pTween->nCurrent;
    }
    else
    {
        const float fNewFrom = pTween->fFrom;
        const float fNewTo = pTween->fTo;
        if (bFlip)
        {
            switch (pTween->nEasing)
            {
            case 1:
                pTween->nEasing = 3;
                break;
            case 2:
                pTween->nEasing = 4;
                break;
            case 3:
                pTween->nEasing = 1;
                break;
            case 4:
                pTween->nEasing = 2;
                break;
            }
        }
        sub_0000000140179760(pTween);
        const float fRatio = fabsf((pTween->fValue - fNewFrom) / (fNewTo + fNewFrom));
        pTween->nCurrent = (unsigned long long)((float)pTween->nTotal * InverseEase(pTween->nEasing, fRatio));
    }
    TWEEN_UpdateValue(pTween);
}
