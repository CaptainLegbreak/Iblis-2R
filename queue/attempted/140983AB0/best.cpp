#include <xmmintrin.h>

struct Range_14097F5C0
{
    float fMin;     // 0x00
    float fMax;     // 0x04
};

struct Series_14097F5C0
{
    void* pFirst;       // 0x00
    void* pLast;        // 0x08
    void* pEnd;         // 0x10
    Range_14097F5C0 tRange; // 0x18
    int nCount;         // 0x20
};

// A series' range and count, as the settings keep them.
struct Axis_140983AB0
{
    Range_14097F5C0 tRange;                 // 0x00
    int nCount;                             // 0x08
    char pad0C[4];
};

// The chart's plain settings.
struct Settings_140983AB0
{
    char pad00[0x5C];
    int nSelected;                          // 0x5C
    Axis_140983AB0 tFirstAxis;              // 0x60
    Axis_140983AB0 tSecondAxis;             // 0x70
};

// The caller's copy of the settings, kept 16-byte aligned.
union Output_140983AB0
{
    __m128 aVectors[8];
    Settings_140983AB0 tSettings;
};

struct Chart_140983AB0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
    Settings_140983AB0 tSettings;           // 0x10
    Series_14097F5C0 aSeries[6];            // 0x90
};

// A lambda's captures: the chart and three indices by reference.
struct Closure_140983AB0
{
    void* pUnused;                          // 0x00
    Chart_140983AB0* pChart;                // 0x08
    unsigned int* pSelected;                // 0x10
    unsigned int* pFirstSeries;             // 0x18
};

// Copies the chart's settings out, with the selection and the two axes taken from the chosen series.
// 0x0000000140983AB0
void sub_0000000140983AB0(Closure_140983AB0* pClosure, Output_140983AB0** ppOutput)
{
    Output_140983AB0* pOutput = *ppOutput;
    const float* pSource = (const float*)&pClosure->pChart->tSettings;
    for (int i = 0; i < 8; ++i)
        pOutput->aVectors[i] = _mm_loadu_ps(pSource + i * 4);
    pOutput->tSettings.nSelected = (int)*pClosure->pSelected;
    const Series_14097F5C0& tFirst = pClosure->pChart->aSeries[*pClosure->pFirstSeries];
    pOutput->tSettings.tFirstAxis.tRange = tFirst.tRange;
    pOutput->tSettings.tFirstAxis.nCount = tFirst.nCount;
    const Series_14097F5C0& tSecond = pClosure->pChart->aSeries[*pClosure->pSelected];
    pOutput->tSettings.tSecondAxis.tRange = tSecond.tRange;
    pOutput->tSettings.tSecondAxis.nCount = tSecond.nCount;
}
