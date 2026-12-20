#include <xmmintrin.h>

struct Quat_140F0C0A0
{
    float x;   // 0x00
    float y;   // 0x04
    float z;   // 0x08
    float w;   // 0x0C
};

// A 3x4 transform; the rotation is the upper-left 3x3.
struct Mat34_140F0C0A0
{
    float m[3][4];
};

// Half the reciprocal square root, from the estimate refined by one Newton-Raphson step.
inline float HalfRSqrt_140F0C0A0(float fValue)
{
    __m128 v = _mm_set_ss(fValue);
    __m128 y = _mm_rsqrt_ss(v);
    __m128 tVyy = _mm_mul_ss(_mm_mul_ss(v, y), y);
    __m128 tHalfY = _mm_mul_ss(y, _mm_set_ss(0.5f));
    __m128 r = _mm_mul_ss(tHalfY, _mm_sub_ss(_mm_set_ss(3.0f), tVyy));
    return _mm_cvtss_f32(r) * 0.5f;
}

// Builds the quaternion for a rotation matrix, working from the largest diagonal term.
// 0x0000000140F0C0A0
Quat_140F0C0A0 sub_0000000140F0C0A0(const Mat34_140F0C0A0* pMatrix)
{
    const float (*m)[4] = pMatrix->m;
    Quat_140F0C0A0 tOut;
    float fTrace = m[0][0] + m[1][1] + m[2][2];
    if (fTrace > 0.0f)
    {
        float s = fTrace + 1.0f;
        float r = HalfRSqrt_140F0C0A0(s);
        tOut.x = (m[1][2] - m[2][1]) * r;
        tOut.y = (m[2][0] - m[0][2]) * r;
        tOut.z = (m[0][1] - m[1][0]) * r;
        tOut.w = r * s;
    }
    else if (m[0][0] > m[1][1] && m[0][0] > m[2][2])
    {
        float s = m[0][0] - m[1][1] - m[2][2] + 1.0f;
        float r = HalfRSqrt_140F0C0A0(s);
        tOut.x = r * s;
        tOut.y = (m[1][0] + m[0][1]) * r;
        tOut.z = (m[2][0] + m[0][2]) * r;
        tOut.w = (m[1][2] - m[2][1]) * r;
    }
    else if (m[1][1] > m[0][0] && m[1][1] > m[2][2])
    {
        float s = m[1][1] - m[0][0] - m[2][2] + 1.0f;
        float r = HalfRSqrt_140F0C0A0(s);
        tOut.x = (m[1][0] + m[0][1]) * r;
        tOut.y = r * s;
        tOut.z = (m[2][1] + m[1][2]) * r;
        tOut.w = (m[2][0] - m[0][2]) * r;
    }
    else
    {
        float s = m[2][2] - (m[0][0] + m[1][1]) + 1.0f;
        float r = HalfRSqrt_140F0C0A0(s);
        tOut.x = (m[2][0] + m[0][2]) * r;
        tOut.y = (m[2][1] + m[1][2]) * r;
        tOut.z = r * s;
        tOut.w = (m[0][1] - m[1][0]) * r;
    }
    return tOut;
}
