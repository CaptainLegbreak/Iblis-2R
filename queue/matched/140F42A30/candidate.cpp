#include <xmmintrin.h>

struct Vec2_140F42A30
{
    float x, y;

    Vec2_140F42A30() {}
    Vec2_140F42A30(float fX, float fY) : x(fX), y(fY) {}
};

static __forceinline float Max(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); }

// The larger of the two in each component.
// 0x0000000140F42A30
Vec2_140F42A30 sub_0000000140F42A30(const Vec2_140F42A30& tA, const Vec2_140F42A30& tB)
{
    Vec2_140F42A30 t;
    t.x = Max(tA.x, tB.x);
    t.y = Max(tA.y, tB.y);
    return t;
}
