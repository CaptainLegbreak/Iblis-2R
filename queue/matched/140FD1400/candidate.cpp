struct Shell_140FD1400
{
    char pad0[0x60];        // 0x00
    float fOuterRadius;     // 0x60
    float fInnerRadius;     // 0x64
};

extern const float g_0000000141735B50;   // 0x0000000141735B50
extern const float g_0000000141735EE0;   // 0x0000000141735EE0

// 0x0000000140FD1400
float sub_0000000140FD1400(const Shell_140FD1400* pShell)
{
    float fOuter = pShell->fOuterRadius;
    float fInner = pShell->fInnerRadius;
    float fVolume = fOuter * fOuter;
    fVolume *= fOuter * g_0000000141735B50;
    if (fInner > 0.0f)
    {
        float fHole = fInner * fInner;
        fHole *= fInner * g_0000000141735EE0;
        fVolume += fHole;
    }
    return fVolume;
}
