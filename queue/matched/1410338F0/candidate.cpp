#include <xmmintrin.h>

struct Vec2_1410338F0
{
    float x, y;

    Vec2_1410338F0() {}
    Vec2_1410338F0(float fX, float fY) : x(fX), y(fY) {}
};

static __forceinline float Min(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b))); }

// The smaller of the two in each component.
// 0x00000001410338F0
Vec2_1410338F0 sub_00000001410338F0(const Vec2_1410338F0& tA, const Vec2_1410338F0& tB)
{
    Vec2_1410338F0 t;
    t.x = Min(tA.x, tB.x);
    t.y = Min(tA.y, tB.y);
    return t;
}
