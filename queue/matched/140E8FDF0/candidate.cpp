#include <emmintrin.h>

struct Vec2_140E8FDF0 {
    float x;   // 0x00
    float y;   // 0x04
};

struct Mask2_140E8FDF0 {
    int n[2];
};

inline unsigned int FloatBits_140E8FDF0(float f)
{
    return (unsigned int)_mm_cvtsi128_si32(_mm_castps_si128(_mm_set_ss(f)));
}

inline bool IsInf_140E8FDF0(float f)
{
    return FloatBits_140E8FDF0(f) == 0x7f800000u || FloatBits_140E8FDF0(f) == 0xff800000u;
}

inline bool IsNan_140E8FDF0(float f)
{
    return (FloatBits_140E8FDF0(f) & 0x7fffffffu) > 0x7f800000u;
}

inline int FiniteMask_140E8FDF0(float f)
{
    return (!IsInf_140E8FDF0(f) && !IsNan_140E8FDF0(f)) ? -1 : 0;
}

// Returns true when both components of the vector are finite (neither infinity nor NaN).
// 0x0000000140E8FDF0
bool sub_0000000140E8FDF0(const Vec2_140E8FDF0* pVec)
{
    Mask2_140E8FDF0 tMask;
    tMask.n[0] = FiniteMask_140E8FDF0(pVec->x);
    tMask.n[1] = FiniteMask_140E8FDF0(pVec->y);
    for (unsigned int i = 0; i < 2; ++i)
    {
        if (!tMask.n[i])
            return false;
    }
    return true;
}
