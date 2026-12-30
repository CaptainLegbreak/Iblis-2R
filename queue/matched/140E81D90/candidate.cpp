#include <xmmintrin.h>

void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
namespace {
struct Vec3_140E82AD0
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08

    __forceinline Vec3_140E82AD0() { sub_00000001402DCFB0(this); }
    __forceinline Vec3_140E82AD0(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    __forceinline Vec3_140E82AD0(const Vec3_140E82AD0& v) = default;
    __forceinline Vec3_140E82AD0(int) {}
    float& operator[](int i) { return (&x)[i]; }
    float operator[](int i) const { return (&x)[i]; }
};
struct Matrix_140E82AD0
{
    float m[4][4];
    Vec3_140E82AD0 Row(int i) const { return *reinterpret_cast<const Vec3_140E82AD0*>(m[i]); }
    __declspec(noinline) Vec3_140E82AD0 TransformPoint(const float* pV) const;
};
// 0x0000000140E82AD0
Vec3_140E82AD0 Matrix_140E82AD0::TransformPoint(const float* pV) const
{
    const Vec3_140E82AD0 vOrigin = Row(3);
    Vec3_140E82AD0 result = vOrigin;
    for (int i = 0; i < 3; ++i)
    {
        Vec3_140E82AD0 t(0);
        for (int j = 0; j < 3; ++j)
            t[j] = *pV * m[i][j];
        for (int j = 0; j < 3; ++j)
            result[j] += t[j];
        ++pV;
    }
    return result;
}
}
struct Vec3_140E82A40
{
    float v[3];
};

struct Box_140E82A40
{
    Vec3_140E82A40 vMin;                    // 0x00
    Vec3_140E82A40 vMax;                    // 0x0C
};

static __forceinline float Min(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b))); }
static __forceinline float Max(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); }

static __forceinline Vec3_140E82A40 Min(const Vec3_140E82A40& a, const Vec3_140E82A40& b)
{
    float aValues[3] = { Min(a.v[0], b.v[0]), Min(a.v[1], b.v[1]), Min(a.v[2], b.v[2]) };
    Vec3_140E82A40 tResult;
    for (int i = 0; i < 3; ++i)
        tResult.v[i] = aValues[i];
    return tResult;
}

static __forceinline Vec3_140E82A40 Max(const Vec3_140E82A40& a, const Vec3_140E82A40& b)
{
    float aValues[3] = { Max(a.v[0], b.v[0]), Max(a.v[1], b.v[1]), Max(a.v[2], b.v[2]) };
    Vec3_140E82A40 tResult;
    for (int i = 0; i < 3; ++i)
        tResult.v[i] = aValues[i];
    return tResult;
}

// Grows the box to contain the point.
// 0x0000000140E82A40
static __declspec(noinline) void sub_0000000140E82A40(Box_140E82A40* pBox, const Vec3_140E82A40& tPoint)
{
    pBox->vMin = Min(pBox->vMin, tPoint);
    pBox->vMax = Max(pBox->vMax, tPoint);
}
struct Object_14038E880_1;
void* sub_00000001404B9E20(Object_14038E880_1* pArg1);   // 0x00000001404B9E20
// A box along the axes.
struct Box_140E81D90
{
    Vec3_140E82AD0 vMin;                    // 0x00
    Vec3_140E82AD0 vMax;                    // 0x0C
};
struct NewBox_140E81D90
{
    Box_140E81D90* p;
};

// The box around a box that a matrix has moved.
// 0x0000000140E81D90
Box_140E81D90* sub_0000000140E81D90(Box_140E81D90* pResult, const Box_140E81D90& tBox, const Matrix_140E82AD0& tMatrix)
{
    Vec3_140E82AD0 aCorners[8];
    aCorners[0] = Vec3_140E82AD0(tBox.vMin.x, tBox.vMin.y, tBox.vMin.z);
    aCorners[1] = Vec3_140E82AD0(tBox.vMax.x, tBox.vMin.y, tBox.vMin.z);
    aCorners[2] = Vec3_140E82AD0(tBox.vMin.x, tBox.vMax.y, tBox.vMin.z);
    aCorners[3] = Vec3_140E82AD0(tBox.vMax.x, tBox.vMax.y, tBox.vMin.z);
    aCorners[4] = Vec3_140E82AD0(tBox.vMin.x, tBox.vMin.y, tBox.vMax.z);
    aCorners[5] = Vec3_140E82AD0(tBox.vMax.x, tBox.vMin.y, tBox.vMax.z);
    aCorners[6] = Vec3_140E82AD0(tBox.vMin.x, tBox.vMax.y, tBox.vMax.z);
    aCorners[7] = Vec3_140E82AD0(tBox.vMax.x, tBox.vMax.y, tBox.vMax.z);
    sub_00000001404B9E20((Object_14038E880_1*)pResult);
    for (int i = 0; i < 8; ++i)
        sub_0000000140E82A40((Box_140E82A40*)pResult, (const Vec3_140E82A40&)tMatrix.TransformPoint(&aCorners[i].x));
    return pResult;
}
