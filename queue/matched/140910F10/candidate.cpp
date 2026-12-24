struct Range_14090CA20
{
    float fMin;     // 0x00
    float fMax;     // 0x04
};

struct Series_14090CA20
{
    void* pFirst;       // 0x00
    void* pLast;        // 0x08
    void* pEnd;         // 0x10
    Range_14090CA20 tRange; // 0x18
    int nCount;         // 0x20
};

// A series' range and count, as the settings keep them.
struct Axis_140910F10
{
    Range_14090CA20 tRange;                 // 0x00
    int nCount;                             // 0x08
    char pad0C[4];
};

// The chart's plain settings.
struct alignas(16) Settings_140910F10
{
    // Written through a member: the copy is then known to be 16-byte aligned.
    Settings_140910F10& Ref() { return *this; }

    char pad00[0x5C];
    int nSelected;                          // 0x5C
    Axis_140910F10 tFirstAxis;              // 0x60
    Axis_140910F10 tSecondAxis;             // 0x70
};

struct Chart_140910F10
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
    Settings_140910F10 tSettings;           // 0x10
    Series_14090CA20 aSeries[6];            // 0x90
};

// A lambda's captures: the chart and three indices by reference.
struct Closure_140910F10
{
    void* pUnused;                          // 0x00
    Chart_140910F10* pChart;                // 0x08
    unsigned int* pSelected;                // 0x10
    unsigned int* pFirstSeries;             // 0x18
};

// Copies the chart's settings out, with the selection and the two axes taken from the chosen series.
// 0x0000000140910F10
void sub_0000000140910F10(Closure_140910F10* pClosure, Settings_140910F10** ppOutput)
{
    Settings_140910F10* pOutput = *ppOutput;
    pOutput->Ref() = pClosure->pChart->tSettings;
    pOutput->nSelected = (int)*pClosure->pSelected;
    const Series_14090CA20& tFirst = pClosure->pChart->aSeries[*pClosure->pFirstSeries];
    pOutput->tFirstAxis.tRange = tFirst.tRange;
    pOutput->tFirstAxis.nCount = tFirst.nCount;
    const Series_14090CA20& tSecond = pClosure->pChart->aSeries[*pClosure->pSelected];
    pOutput->tSecondAxis.tRange = tSecond.tRange;
    pOutput->tSecondAxis.nCount = tSecond.nCount;
}
