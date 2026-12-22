#include <math.h>
#include <algorithm>

// Inertial blending of one float (Bollo, "Inertialization", GDC 2018): the offset left at time fTime of a transition
// that starts at fX with velocity fV and reaches zero, at rest, after fDuration.
// 0x00000001409AC510
float sub_00000001409AC510_Inertialize(float fX, float fV, float fTime, float fDuration)
{
    float fStart = fX;
    if (fX < 0.0f)
    {
        fX = -fX;
        fV = -fV;
    }
    bool bNegative = fStart < 0.0f;
    float v0 = std::min(fV, 0.0f);
    float t1 = fDuration;
    if (fabsf(v0) > 0.001f)
        t1 = std::min(-5.0f * (fX / v0), t1);
    if (t1 < 0.0f)
        t1 = fDuration;
    float t12 = t1 * t1;
    float t13 = t1 * t1 * t1;
    float t14 = t13 * t1;
    float t15 = t14 * t1;
    float a0 = 0.0f;
    if (t1 != 0.0f)
        a0 = (-8.0f * v0 * t1 - 20.0f * fX) / t12;
    a0 = std::max(a0, 0.0f);
    float A = -(a0 * t12 + 6.0f * v0 * t1 + 12.0f * fX) / (2.0f * t15);
    float B = (3.0f * a0 * t12 + 16.0f * v0 * t1 + 30.0f * fX) / (2.0f * t14);
    float C = -(3.0f * a0 * t12 + 12.0f * v0 * t1 + 20.0f * fX) / (2.0f * t13);
    float D = 0.5f * a0;
    float t = std::min(t1, fTime);
    float t2 = t * t;
    float t3 = t2 * t;
    float t4 = t3 * t;
    float t5 = t4 * t;
    float x = A * t5 + B * t4 + C * t3 + D * t2 + v0 * t + fX;
    return bNegative ? -x : x;
}
