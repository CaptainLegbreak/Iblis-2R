// Moves the current value toward its target by the rate times the step: snaps to the target when the step would
// overshoot, otherwise clamps the advanced value to 0..64. Does nothing when already there or when frozen.
extern "C" double fabs(double);
#pragma intrinsic(fabs)

float PATH_WrapDirectionValue(float fValue, float fMin, float fMax);   // 0x000000014026A2F0

inline float AbsF_14026C610(float f)
{
    return (float)fabs(f);
}

struct Mover_14026C610
{
    char unk0x00[0x48];
    unsigned char nFlags;         // 0x48 (0x40 = frozen)
    char unk0x49[0x37];
    float fCurrent;               // 0x80
    float fTarget;                // 0x84
    float fRate;                  // 0x88
};

// 0x000000014026C610
void sub_000000014026C610(Mover_14026C610* pThis, float fStep)
{
    if (pThis->fCurrent == pThis->fTarget || (pThis->nFlags & 0x40))
        return;
    const float fDelta = fStep * pThis->fRate;
    if (AbsF_14026C610(fDelta) > AbsF_14026C610(pThis->fTarget - pThis->fCurrent))
        pThis->fCurrent = pThis->fTarget;
    else
        pThis->fCurrent = PATH_WrapDirectionValue(pThis->fCurrent + fDelta, 0.0f, 64.0f);
}
