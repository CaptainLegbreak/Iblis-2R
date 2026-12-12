struct Shell_1410556D0
{
    char pad0[0x60];        // 0x00
    float fOuterRadius;     // 0x60
    float fInnerRadius;     // 0x64
};

extern const float g_0000000141822810;   // 0x0000000141822810
extern const float g_0000000141822BA0;   // 0x0000000141822BA0

// 0x00000001410556D0
float sub_00000001410556D0(const Shell_1410556D0* pShell)
{
    float fOuter = pShell->fOuterRadius;
    float fInner = pShell->fInnerRadius;
    float fVolume = fOuter * fOuter;
    fVolume *= fOuter * g_0000000141822810;
    if (fInner > 0.0f)
    {
        float fHole = fInner * fInner;
        fHole *= fInner * g_0000000141822BA0;
        fVolume += fHole;
    }
    return fVolume;
}
