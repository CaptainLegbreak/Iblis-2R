#include <xmmintrin.h>

struct Vector3_1410750C0
{
    float a[3];
    Vector3_1410750C0() {}
    Vector3_1410750C0(float x, float y, float z) { a[0] = x; a[1] = y; a[2] = z; }
    float& operator[](int i) { return a[i]; }
    const float& operator[](int i) const { return a[i]; }
};

struct Axes_1410750C0
{
    Vector3_1410750C0 tFirst;               // 0x00
    Vector3_1410750C0 tSecond;              // 0x0C
};

struct Shape_1410750C0
{
    char pad00[0x60];
    float fScale;                           // 0x60
    float f64;                              // 0x64
    float fBlend;                           // 0x68
    float aSize[3];                         // 0x6C

    Axes_1410750C0 GetAxes() const;
};

// Scales the size by the scale; below half blend it narrows x and z by sqrt(1 - (1 - 2 * blend)^2). Returns the
// mirrored vector (x and z negated, y scaled by 1 - 2 * blend) and the vector itself.
// 0x00000001410750C0
Axes_1410750C0 Shape_1410750C0::GetAxes() const
{
    float fScaleValue = fScale;
    float fBlendValue = fBlend;
    Vector3_1410750C0 tSize;
    tSize[0] = fScaleValue * aSize[0];
    tSize[1] = fScaleValue * aSize[1];
    tSize[2] = fScaleValue * aSize[2];
    if (fBlendValue < 0.5f)
    {
        float fEdge = 1.0f - (fBlendValue + fBlendValue);
        float fRoot = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(1.0f - fEdge * fEdge)));
        tSize = Vector3_1410750C0(fRoot * tSize[0], tSize[1], tSize[2] * fRoot);
    }
    Axes_1410750C0 tAxes;
    tAxes.tFirst = Vector3_1410750C0(-tSize[0], tSize[1] - (tSize[1] + tSize[1]) * fBlendValue, -tSize[2]);
    tAxes.tSecond = tSize;
    return tAxes;
}
