#include <xmmintrin.h>
struct Vec2_1400D5780
{
    float x;                                // 0x00
    float y;                                // 0x04
    Vec2_1400D5780() = default;
    Vec2_1400D5780(float fX, float fY) : x(fX), y(fY) {}
};
inline Vec2_1400D5780 operator+(const Vec2_1400D5780& a, const Vec2_1400D5780& b) { return {a.x + b.x, a.y + b.y}; }
inline Vec2_1400D5780 operator-(const Vec2_1400D5780& a, const Vec2_1400D5780& b) { return {a.x - b.x, a.y - b.y}; }
inline Vec2_1400D5780 operator*(float f, const Vec2_1400D5780& a) { return {f * a.x, f * a.y}; }
inline Vec2_1400D5780 operator*(const Vec2_1400D5780& a, float f) { return {a.x * f, a.y * f}; }
inline float SquareRoot(float f) { return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(f))); }
inline float Length(const Vec2_1400D5780& t) { return SquareRoot(t.x * t.x + t.y * t.y); }
inline Vec2_1400D5780 Normalize(const Vec2_1400D5780& t) { return (1.0f / Length(t)) * t; }
bool sub_00000001400D5890(void* pController, int nTarget, float x, float y);   // 0x00000001400D5890
struct Fitter_1400D5020
{
    int nCount;                             // 0x00

    Vec2_1400D5780 Fit(int nCount, Vec2_1400D5780 tPoint, Vec2_1400D5780 tB, float* pScore);   // 0x00000001400D5020
};

// The farthest place towards the wanted one that the controller can reach, going back one step at a time, and its distance.
// 0x00000001400D5020
Vec2_1400D5780 Fitter_1400D5020::Fit(int nTarget, Vec2_1400D5780 tWanted, Vec2_1400D5780 tStart, float* pDistance)
{
    const Vec2_1400D5780 tWay = tWanted - tStart;
    float fDistance = Length(tWay);
    Vec2_1400D5780 tResult = tWanted;
    if (!sub_00000001400D5890(this, nTarget, tResult.x, tResult.y))
    {
        const Vec2_1400D5780 tStep = Normalize(tWay);
        fDistance -= 1.0f;
        Vec2_1400D5780 tPlace = tStart + tStep * fDistance;
        while (fDistance > 0.0f && !sub_00000001400D5890(this, nTarget, tPlace.x, tPlace.y))
        {
            fDistance -= 1.0f;
            tPlace = tStart + fDistance * tStep;
        }
        if (0.0f >= fDistance)
            tPlace = tStart + tStep;
        tResult = tPlace;
    }
    *pDistance = fDistance;
    return tResult;
}
