#include <xmmintrin.h>

struct Vec2_140FAF620
{
    float x, y;

    Vec2_140FAF620() {}
    Vec2_140FAF620(float fX, float fY) : x(fX), y(fY) {}
};

static __forceinline float Min(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b))); }

// The smaller of the two in each component.
// 0x0000000140FAF620
Vec2_140FAF620 sub_0000000140FAF620(const Vec2_140FAF620& tA, const Vec2_140FAF620& tB)
{
    Vec2_140FAF620 t;
    t.x = Min(tA.x, tB.x);
    t.y = Min(tA.y, tB.y);
    return t;
}
