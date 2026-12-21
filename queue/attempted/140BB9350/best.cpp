// Converts a thumbstick's raw axes to floats in [-1, 1], zeroing both when the stick is inside the dead zone
// (a radius of 10349 raw units).
#include <math.h>

static inline const float& Clamp_140BB9350(const float& fValue, const float& fLow, const float& fHigh)
{
    return fValue < fLow ? fLow : (fHigh < fValue ? fHigh : fValue);
}

// 0x0000000140BB9350
void sub_0000000140BB9350(short nX, short nY, short nUnused1, short nUnused2, float* pX, float* pY)
{
    *pX = nX;
    *pY = nY;
    float fLength = sqrtf(*pX * *pX + *pY * *pY);
    if (fLength <= 10349.0f)
    {
        *pX = 0.0f;
        *pY = 0.0f;
        return;
    }
    *pX = Clamp_140BB9350(*pX / 32767.0f, -1.0f, 1.0f);
    *pY = Clamp_140BB9350(*pY / 32767.0f, -1.0f, 1.0f);
}
