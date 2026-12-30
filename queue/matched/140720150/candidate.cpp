// iblis: std:c++17
#include <emmintrin.h>

struct Transform_1406F1550
{
    __m128 vX;                              // 0x00
    __m128 vY;                              // 0x10
    __m128 vZ;                              // 0x20
    __m128 vPosition;                       // 0x30
};
static const __m128 g_0000000141577E20 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141577E20
static const __m128 g_00000001415780A0 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x00000001415780A0
static const __m128 g_0000000141578090 = { 0.0f, 0.0f, 0.0f, 1.0f };   // 0x0000000141578090
static const __m128 g_0000000141577070 = _mm_castsi128_ps(_mm_setr_epi32(-1, -1, -1, 0));   // 0x0000000141577070
static const __m128 g_0000000141737850 = _mm_castsi128_ps(_mm_set1_epi32(0x057A0000));   // 0x0000000141737850

inline __m128 SplatX(__m128 v) { return _mm_shuffle_ps(v, v, 0); }
inline __m128 Cross(__m128 a, __m128 b)
{
    __m128 a1 = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 b1 = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
    a1 = _mm_mul_ps(a1, b);
    b1 = _mm_mul_ps(a, b1);
    __m128 c = _mm_sub_ps(b1, a1);
    return _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 0, 2, 1));
}
inline __m128 Rotate(__m128 q, __m128 v)
{
    __m128 t = _mm_add_ps(Cross(q, v), _mm_mul_ps(_mm_shuffle_ps(q, q, _MM_SHUFFLE(3, 3, 3, 3)), v));
    t = Cross(q, t);
    return _mm_add_ps(v, _mm_add_ps(t, t));
}
inline __m128 InverseRotate(__m128 q, __m128 v)
{
    __m128 t = _mm_add_ps(Cross(v, q), _mm_mul_ps(_mm_shuffle_ps(q, q, _MM_SHUFFLE(3, 3, 3, 3)), v));
    t = Cross(t, q);
    return _mm_add_ps(v, _mm_add_ps(t, t));
}
inline __m128 Negate(__m128 v) { return _mm_xor_ps(_mm_set1_ps(-0.0f), v); }
inline __m128 Abs(__m128 v)
{
    const __m128i vZero = _mm_setzero_si128();
    return _mm_and_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_cmpeq_epi32(vZero, vZero), 1)), v);
}
inline __m128 Select(__m128 vMask, __m128 a, __m128 b) { return _mm_or_ps(_mm_and_ps(vMask, a), _mm_andnot_ps(vMask, b)); }
// One over v, or zero where v is about zero.
inline __m128 Invert(__m128 v)
{
    const __m128 vInverse = _mm_div_ps(_mm_set1_ps(1.0f), v);
    return Select(_mm_cmpgt_ps(Abs(v), g_0000000141737850), vInverse, g_0000000141577E20);
}
inline __m128 SetW(__m128 v, __m128 w)
{
    v = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 2, 1, 3));
    v = _mm_move_ss(v, w);
    return _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 2, 1, 3));
}
inline __m128 Rotate(const Transform_1406F1550& t, __m128 v)
{
    const __m128 x = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 y = _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 z = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 r = _mm_mul_ps(x, t.vX);
    r = _mm_add_ps(_mm_mul_ps(y, t.vY), r);
    return _mm_add_ps(_mm_mul_ps(z, t.vZ), r);
}
// The matrix that does what a cross product with v does.
inline Transform_1406F1550 CrossMatrix(__m128 v)
{
    const __m128 a = SetW(v, g_00000001415780A0);
    const __m128 b = Negate(a);
    Transform_1406F1550 t;
    t.vX = _mm_shuffle_ps(a, b, 219);
    t.vY = _mm_shuffle_ps(b, a, 206);
    t.vZ = _mm_shuffle_ps(a, b, 205);
    t.vZ = _mm_shuffle_ps(t.vZ, t.vZ, 248);
    t.vPosition = g_00000001415780A0;
    return t;
}
inline Transform_1406F1550 Multiply(const Transform_1406F1550& a, const Transform_1406F1550& b)
{
    Transform_1406F1550 t;
    t.vX = Rotate(a, b.vX);
    t.vY = Rotate(a, b.vY);
    t.vZ = Rotate(a, b.vZ);
    t.vPosition = g_0000000141578090;
    return t;
}
inline Transform_1406F1550 Subtract(const Transform_1406F1550& a, const Transform_1406F1550& b)
{
    const Transform_1406F1550 t = { _mm_sub_ps(a.vX, b.vX), _mm_sub_ps(a.vY, b.vY), _mm_sub_ps(a.vZ, b.vZ), _mm_sub_ps(a.vPosition, b.vPosition) };
    return t;
}
inline Transform_1406F1550 Add(const Transform_1406F1550& a, const Transform_1406F1550& b)
{
    const Transform_1406F1550 t = { _mm_add_ps(a.vX, b.vX), _mm_add_ps(a.vY, b.vY), _mm_add_ps(a.vZ, b.vZ), _mm_add_ps(a.vPosition, b.vPosition) };
    return t;
}
inline Transform_1406F1550 Scale(__m128 v, const Transform_1406F1550& a)
{
    const Transform_1406F1550 t = { _mm_mul_ps(v, a.vX), _mm_mul_ps(v, a.vY), _mm_mul_ps(v, a.vZ), _mm_mul_ps(v, a.vPosition) };
    return t;
}
// The volume that three vectors span.
inline __m128 TripleProduct(const __m128& a, const __m128& b, const __m128& c)
{
    const __m128 c1 = _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 1, 0, 2));
    const __m128 b0 = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 b1 = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 1, 0, 2));
    const __m128 c0 = _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 q = _mm_mul_ps(b1, c0);
    const __m128 p = _mm_mul_ps(b0, c1);
    const __m128 v = _mm_mul_ps(a, _mm_sub_ps(p, q));
    const __m128 x = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 y = _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 z = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2));
    return _mm_add_ps(_mm_add_ps(x, y), z);
}
inline __m128 Pack(__m128 x, __m128 y, __m128 z)
{
    __m128 v = _mm_unpacklo_ps(x, y);
    v = _mm_movelh_ps(v, z);
    return _mm_and_ps(v, g_0000000141577070);
}
// The x for which a * x is b, by Cramer's rule.
inline __m128 Solve(const Transform_1406F1550& a, __m128 b)
{
    const __m128 vInverse = Invert(TripleProduct(a.vX, a.vY, a.vZ));
    const __m128 x = TripleProduct(b, a.vY, a.vZ);
    const __m128 y = TripleProduct(a.vX, b, a.vZ);
    const __m128 z = TripleProduct(a.vX, a.vY, b);
    return _mm_mul_ps(vInverse, Pack(x, y, z));
}

// The angular velocity after a step in which the body's own spin turns it: one Newton step on the implicit equation,
// worked out in the body's space.
// 0x0000000140720150
__m128 sub_0000000140720150(const __m128* pRotation, const Transform_1406F1550* pInertia, const __m128* pAngular, const __m128* pStep)
{
    __m128 vAngular = InverseRotate(*pRotation, *pAngular);
    const __m128 vMomentum = Rotate(*pInertia, vAngular);
    const __m128 vError = _mm_mul_ps(*pStep, Cross(vAngular, vMomentum));
    const Transform_1406F1550 tMomentum = CrossMatrix(vMomentum);
    const Transform_1406F1550 tAngular = CrossMatrix(vAngular);
    const Transform_1406F1550 tTurned = Multiply(tAngular, *pInertia);
    const Transform_1406F1550 tChange = Subtract(tTurned, tMomentum);
    const Transform_1406F1550 tScaled = Scale(*pStep, tChange);
    const Transform_1406F1550 tJacobian = Add(*pInertia, tScaled);
    vAngular = _mm_sub_ps(vAngular, Solve(tJacobian, vError));
    return Rotate(*pRotation, vAngular);
}
