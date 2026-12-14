struct Fade_1407D0080
{
    char unk0x00[0x0C];
    float fValue0;                          // 0x0C
    float fValue1;                          // 0x10
    bool bDone;                             // 0x14
    float fStart0;                          // 0x18
    float fStart1;                          // 0x1C
    float fDelay;                           // 0x20
    float fTime;                            // 0x24
    float fDuration;                        // 0x28
};

inline float Lerp_1407D0080(float fFrom, float fTo, float fT)
{
    return fFrom * (1.0f - fT) + fTo * fT;
}

// Advances the fade by fDelta (a negative time stays at 0). After the delay, both values fade from their start values
// to 0 over the duration; once delay and duration have passed, the values are 0 and the fade is done.
// 0x00000001407D0080
void sub_00000001407D0080(Fade_1407D0080* pFade, float fDelta)
{
    if (pFade->fTime >= 0.0f)
        pFade->fTime += fDelta;
    else
        pFade->fTime = 0.0f;
    float fTime = pFade->fTime;
    if (fTime >= pFade->fDelay + pFade->fDuration)
    {
        pFade->bDone = true;
        pFade->fValue0 = 0.0f;
        pFade->fValue1 = 0.0f;
        return;
    }
    if (fTime >= pFade->fDelay)
    {
        float fT = (fTime - pFade->fDelay) / pFade->fDuration;
        pFade->fValue0 = Lerp_1407D0080(pFade->fStart0, 0.0f, fT);
        pFade->fValue1 = Lerp_1407D0080(pFade->fStart1, 0.0f, fT);
    }
}
