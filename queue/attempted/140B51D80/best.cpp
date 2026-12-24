#include <xmmintrin.h>

inline __m128 SetX_140B51D80(__m128 v, float x)
{
    __m128 vResult = _mm_set_ss(x);
    vResult = _mm_move_ss(v, vResult);
    return vResult;
}

inline __m128 SetY_140B51D80(__m128 v, float y)
{
    __m128 vResult = _mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 2, 0, 1));
    __m128 vTemp = _mm_set_ss(y);
    vResult = _mm_move_ss(vResult, vTemp);
    vResult = _mm_shuffle_ps(vResult, vResult, _MM_SHUFFLE(3, 2, 0, 1));
    return vResult;
}

inline __m128 SetZ_140B51D80(__m128 v, float z)
{
    __m128 vResult = _mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 0, 1, 2));
    __m128 vTemp = _mm_set_ss(z);
    vResult = _mm_move_ss(vResult, vTemp);
    vResult = _mm_shuffle_ps(vResult, vResult, _MM_SHUFFLE(3, 0, 1, 2));
    return vResult;
}

struct alignas(16) Vector4_140B51D80
{
    float x, y, z, w;

    __m128 Get() const { return _mm_load_ps(&x); }
    void Set(__m128 m) { _mm_store_ps(&x, m); }
};

struct Row_140B51D80
{
    float x, y, z, w;
};

struct Matrix_140B51D80
{
    Row_140B51D80 r0, r1, r2, r3;
};

inline Row_140B51D80 ToRow_140B51D80(const Vector4_140B51D80& v)
{
    return *(const Row_140B51D80*)&v;
}

// An off-centre orthographic projection: scales of 2/width, 2/height and 1/depth, and the matching offsets.
// 0x0000000140B51D80
Matrix_140B51D80 sub_0000000140B51D80(float fLeft, float fRight, float fBottom, float fTop, float fNear, float fFar)
{
    Matrix_140B51D80 tResult;
    Vector4_140B51D80 v;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 0.0f;
    v.Set(SetX_140B51D80(v.Get(), 2.0f / (fRight - fLeft)));
    _mm_storeu_ps(&tResult.r0.x, v.Get());
    v.x = 0.0f;
    v.z = 0.0f;
    v.w = 0.0f;
    v.Set(SetY_140B51D80(v.Get(), 2.0f / (fTop - fBottom)));
    _mm_storeu_ps(&tResult.r1.x, v.Get());
    v.x = 0.0f;
    v.y = 0.0f;
    v.w = 0.0f;
    v.Set(SetZ_140B51D80(v.Get(), 1.0f / (fFar - fNear)));
    _mm_storeu_ps(&tResult.r2.x, v.Get());
    v.w = 1.0f;
    v.Set(SetX_140B51D80(v.Get(), -(fLeft + fRight) / (fRight - fLeft)));
    v.Set(SetY_140B51D80(v.Get(), -(fBottom + fTop) / (fTop - fBottom)));
    v.Set(SetZ_140B51D80(v.Get(), -fNear / (fFar - fNear)));
    _mm_storeu_ps(&tResult.r3.x, v.Get());
    return tResult;
}
