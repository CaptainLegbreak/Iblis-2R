// Builds a normalised quaternion from Euler angles (radians, x/y/z), normalising with
// the SSE reciprocal square root plus one Newton step, guarded against zero and infinity.

#include <math.h>
#include <xmmintrin.h>
#include <emmintrin.h>

struct Vector3_140F68050
{
    float x;
    float y;
    float z;
};

struct Quaternion_140F68050
{
    float x;
    float y;
    float z;
    float w;
};

// 0x0000000140F68050
Quaternion_140F68050 sub_0000000140F68050(const Vector3_140F68050& tEuler)
{
    float fHalfX = tEuler.x * 0.5f;
    float sx = sinf(fHalfX);
    float cx = cosf(fHalfX);
    float fHalfY = tEuler.y * 0.5f;
    float sy = sinf(fHalfY);
    float cy = cosf(fHalfY);
    float fHalfZ = tEuler.z * 0.5f;
    float sz = sinf(fHalfZ);
    float cz = cosf(fHalfZ);

    float czcy = cz * cy;
    float szcy = sz * cy;
    float czsy = cz * sy;
    float szsy = sz * sy;

    Quaternion_140F68050 q;
    q.x = czcy * sx - szsy * cx;
    q.y = czsy * cx + szcy * sx;
    q.z = szcy * cx - czsy * sx;
    q.w = szsy * sx + czcy * cx;

    __m128 v = _mm_set_ss(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
    __m128 r = _mm_rsqrt_ss(v);
    __m128 vrr = _mm_mul_ss(_mm_mul_ss(v, r), r);
    __m128 mask = _mm_and_ps(_mm_cmpneq_ss(v, _mm_castsi128_ps(_mm_cvtsi32_si128(0x7F800000))), _mm_cmpneq_ss(v, _mm_setzero_ps()));
    __m128 t = _mm_and_ps(mask, vrr);
    float fInv = _mm_cvtss_f32(_mm_mul_ss(_mm_mul_ss(r, _mm_set_ss(0.5f)), _mm_sub_ss(_mm_set_ss(3.0f), t)));

    q.x *= fInv;
    q.y *= fInv;
    q.z *= fInv;
    q.w *= fInv;
    return q;
}
