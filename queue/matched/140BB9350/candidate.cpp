// Converts a thumbstick's raw axes to floats in [-1, 1], zeroing both when the stick is inside the dead zone
// (a radius of 10349 raw units).
#include <math.h>

static inline const float& Clamp_140BB9350(const float& fValue, const float& fLow, const float& fHigh)
{
    return fValue < fLow ? fLow : (fHigh < fValue ? fHigh : fValue);
}

// non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
struct Param3_140BB9350 { short value; };
// non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
struct Param2_140BB9350 { short value; };
// 0x0000000140BB9350
void sub_0000000140BB9350(short nX, short nY, Param2_140BB9350 nUnused1_p, Param3_140BB9350 nUnused2_p, float* pX, float* pY)
{
    Param2_140BB9350 nUnused1_c = nUnused1_p;
    Param3_140BB9350 nUnused2_c = nUnused2_p;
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
