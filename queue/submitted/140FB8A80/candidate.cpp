// Rescales a table of 256 samples when the frequency changes; below a small limit it only turns the table off.
// iblis: fp:fast

struct Owner_140FB8A80
{
    char pad00[0x18];
    float* pValues;                         // 0x18, 256 of them
    bool bOff;                              // 0x20
    float fScale;                           // 0x24

    void sub_0000000140FB8A80(float f);
};

// 0x0000000140FB8A80
void Owner_140FB8A80::sub_0000000140FB8A80(float f)
{
    if (f < 0.00001f)
    {
        bOff = true;
        return;
    }
    bOff = false;
    const float fOld = fScale;
    fScale = f;
    const float fOldPi = fOld * 3.14159265f;
    const float fNewPi = f * 3.14159265f;
    const float fOldLow = 6.2831853f - fOldPi;
    const float fNewLow = 6.2831853f - fNewPi;
    const float fRatio = fNewPi / fOldPi;
    for (unsigned i = 0; i < 256; ++i)
        pValues[i] = (pValues[i] - fOldLow) * fRatio + fNewLow;
}
