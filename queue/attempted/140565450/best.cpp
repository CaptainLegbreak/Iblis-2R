// 0x0000000140565450  starts a fade towards fully in (1) or fully out (0) unless one is already running that way:
// sets the fade's target, start and duration (scaled by the remaining distance) and returns the current level.

struct FadeTarget_140565450
{
    float fLevel;           // 0x00
    float fUnknown04;       // 0x04
};

struct Fade_140565450
{
    float fLevel;           // 0x00
    float fLimit;           // 0x04
    float fUnknown08;       // 0x08
    float fStart;           // 0x0C
    FadeTarget_140565450 tTarget;   // 0x10
    float fDuration;        // 0x18
};

struct FadeTimes_140565450
{
    char aUnknown00[0x1C];
    float fFadeInTime;      // 0x1C
    float fFadeOutTime;     // 0x20
};

static inline const float& Min_140565450(const float& a, const float& b)
{
    return (b < a) ? b : a;
}

struct Fader_140565450
{
    float StartFade(Fade_140565450* pFade, const FadeTimes_140565450* pTimes, bool bIn);
};

// 0x0000000140565450
float Fader_140565450::StartFade(Fade_140565450* pFade, const FadeTimes_140565450* pTimes, bool bIn)
{
    float fLevel = pFade->fLevel;
    float fDuration = pFade->fDuration;
    float fCurrent = Min_140565450(pFade->fLimit, pFade->fLevel);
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
            FadeTarget_140565450 tTarget = { 0.0f, 0.0f };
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
        pFade->fDuration = fTime;
        pFade->fStart = fLevel;
        FadeTarget_140565450 tTarget = { 1.0f, 0.0f };
        pFade->tTarget = tTarget;
    }
    return fCurrent;
}
