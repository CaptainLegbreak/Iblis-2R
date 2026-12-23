struct Values_140CFE850
{
    int unk00[4];
    int nKey;                       // 0x10
};

struct sub_0000000140CFE800_Event
{
    unsigned long long id;          // 0x00
    unsigned long long nName;       // 0x08
    const Values_140CFE850* pValues;    // 0x10
};

struct sub_0000000140CFE800_Widget
{
    unsigned char pad00[0x1E8];
    float fValue;                   // 0x1E8
    float fMinimum;                 // 0x1EC
    float fMaximum;                 // 0x1F0
    float fStep;                    // 0x1F4
};

struct UI
{
    unsigned char pad00[0xB8];
    bool pending;                   // 0xB8
};

extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
void sub_0000000140CFF4D0(sub_0000000140CFE800_Widget*, sub_0000000140CFE800_Event*);   // 0x0000000140CFF4D0

static __forceinline const float& Clamp_140CFE850(const float& f, const float& fLow, const float& fHigh)
{
    return f < fLow ? fLow : (fHigh < f ? fHigh : f);
}

static __forceinline void Add_140CFE850(sub_0000000140CFE800_Widget* pThis, float f)
{
    pThis->fValue = f;
    pThis->fValue = Clamp_140CFE850(pThis->fValue, pThis->fMinimum, pThis->fMaximum);
}

// True when the event was one of the four keys and the value was moved.
static __forceinline bool Handle_140CFE850(sub_0000000140CFE800_Widget* pThis, const sub_0000000140CFE800_Event* pEvent, const Values_140CFE850* pValues)
{
    switch (pEvent->nName)
    {
    case 0x0C6C9A21286AF9D8ull:
        switch (pValues->nKey)
        {
        case 0x26: Add_140CFE850(pThis, pThis->fValue + pThis->fStep); return true;
        case 0x28: Add_140CFE850(pThis, pThis->fValue - pThis->fStep); return true;
        }
        break;
    case 0x1E439768F7DD4594ull:
        switch (pValues->nKey)
        {
        case 15: Add_140CFE850(pThis, pThis->fValue + pThis->fStep); return true;
        case 16: Add_140CFE850(pThis, pThis->fValue - pThis->fStep); return true;
        }
        break;
    }
    return false;
}

// Moves the value one step up or down for the arrow keys and the matching pad buttons, within its limits.
// Everything else goes to the base class.
// 0x0000000140CFE850
void sub_0000000140CFE850(sub_0000000140CFE800_Widget* pThis, sub_0000000140CFE800_Event* pEvent)
{
    const Values_140CFE850* pValues = pEvent->pValues;
    UI* pUI = g_0000000141EF6910;
    if ((!pUI || !pUI->pending) && Handle_140CFE850(pThis, pEvent, pValues))
    {
        if (pUI)
            pUI->pending = true;
    }
    else
        sub_0000000140CFF4D0(pThis, pEvent);
}
