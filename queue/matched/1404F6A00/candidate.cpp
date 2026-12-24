// 0x00000001404F6A00  starts a fade towards fully in (1) or fully out (0) unless one is already running that way:
// sets the fade's target, start and duration (scaled by the remaining distance) and returns the current level.

struct FadeTarget_1404F6A00
{
    float fLevel;           // 0x00
    float fUnknown04;       // 0x04
};

struct Fade_1404F6A00
{
    float fLevel;           // 0x00
    float fLimit;           // 0x04
    float fUnknown08;       // 0x08
    float fStart;           // 0x0C
    FadeTarget_1404F6A00 tTarget;   // 0x10
    float fDuration;        // 0x18
};

struct FadeTimes_1404F6A00
{
    char aUnknown00[0x1C];
    float fFadeInTime;      // 0x1C
    float fFadeOutTime;     // 0x20
};

static inline const float& Min_1404F6A00(const float& a, const float& b)
{
    return (b < a) ? b : a;
}

struct Fader_1404F6A00
{
    float StartFade(Fade_1404F6A00* pFade, const FadeTimes_1404F6A00* pTimes, bool bIn);
};

// 0x00000001404F6A00
float Fader_1404F6A00::StartFade(Fade_1404F6A00* pFade, const FadeTimes_1404F6A00* pTimes, bool bIn)
{
    float fLevel = pFade->fLevel;
    float fDuration = pFade->fDuration;
    float fCurrent = Min_1404F6A00(pFade->fLimit, pFade->fLevel);
    if (!bIn)
    {
        if ((fDuration > 0.0f && pFade->tTarget.fLevel > fLevel) || fCurrent == 1.0f)
        {
            float fTime = fCurrent * pTimes->fFadeOutTime;
            if (0.0f == fLevel)
                return fCurrent;
            if (pFade->tTarget.fLevel == 0.0f && fDuration == fTime)
                return fCurrent;
            pFade->fDuration = fTime;
            FadeTarget_1404F6A00 tTarget = { 0.0f, 0.0f };
            pFade->tTarget = tTarget;
            pFade->fStart = fLevel;
        }
        return fCurrent;
    }
    if ((fDuration > 0.0f && fLevel > pFade->tTarget.fLevel) || fCurrent == 0.0f)
    {
        float fTime = (1.0f - fCurrent) * pTimes->fFadeInTime;
        if (1.0f == fLevel)
            return fCurrent;
        if (pFade->tTarget.fLevel == 1.0f && fDuration == fTime)
            return fCurrent;
        pFade->fStart = fLevel;
        pFade->fDuration = fTime;
        FadeTarget_1404F6A00 tTarget = { 1.0f, 0.0f };
        pFade->tTarget = tTarget;
    }
    return fCurrent;
}
