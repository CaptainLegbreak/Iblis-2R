extern "C" float expf(float x);

template <class T> inline const T& Min_140C83F10(const T& a, const T& b) { return (b < a) ? b : a; }
template <class T> inline const T& Max_140C83F10(const T& a, const T& b) { return (a < b) ? b : a; }
template <class T> inline const T& Clamp_140C83F10(const T& v, const T& lo, const T& hi)
{
    return (v < lo) ? lo : (hi < v) ? hi : v;
}

// One tracked value: whether it has a sample yet, its range and its smoothed value.
struct Track_140C83F10
{
    bool bSeen;                             // +0x00
    float fMin;                             // +0x08
    float fMax;                             // +0x10
    float fSmoothed;                        // +0x18
};

struct Tracks_140C83F10
{
    struct
    {
        bool bSeen;                         // +0x00
        char pad01[7];
        float fMin;                         // +0x08
        char pad0C[4];
        float fMax;                         // +0x10
        char pad14[4];
        float fSmoothed;                    // +0x18
        char pad1C[4];
    } aTracks[7];                           // 0x00, slots 2 to 6 are the tracks
    float fTimeConstant;                    // 0xE0
    float fStep;                            // 0xE4
};

// Adds a sample to track nIndex: widens its range and moves its smoothed value toward the sample by
// 1 - exp(-step / 500), clamped to [0, 1].
// 0x0000000140C83F10
void sub_0000000140C83F10(Tracks_140C83F10* pThis, int nIndex, float fValue)
{
    float fStep = pThis->fStep;
    long long nSlot = (long long)nIndex + 2;
    if (pThis->aTracks[nSlot].bSeen)
    {
        pThis->aTracks[nSlot].fMin = Min_140C83F10(fValue, pThis->aTracks[nSlot].fMin);
        pThis->aTracks[nSlot].fMax = Max_140C83F10(fValue, pThis->aTracks[nSlot].fMax);
    }
    else
    {
        pThis->aTracks[nSlot].fMin = fValue;
        pThis->aTracks[nSlot].bSeen = true;
        pThis->aTracks[nSlot].fMax = fValue;
    }
    float fAlpha = Clamp_140C83F10(1.0f - expf(-fStep / 500.0f), 0.0f, 1.0f);
    pThis->aTracks[nSlot].fSmoothed = (1.0f - fAlpha) * pThis->aTracks[nSlot].fSmoothed + fAlpha * fValue;
}
