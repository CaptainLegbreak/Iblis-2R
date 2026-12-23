#include <xmmintrin.h>
// Adds a push to the forces on a body's particles that lie within its ellipsoid: along one direction, or away from its centre.
struct Push_140776910
{
    __m128 vDirection;                      // 0x00
    __m128 vCentre;                         // 0x10
    char unk0x20[0x10];
    float fStrength;                        // 0x30
    float fRadius;                          // 0x34
    char unk0x38[0x10];
    int nMode;                              // 0x48
};
struct Body_140776910
{
    char unk0x000[0xD8];
    float fMass;                            // 0x0D8
    short nParticles;                       // 0x0DC
    char unk0x0DE[4];
    short nFixed;                           // 0x0E2
    char unk0x0E4[0x24];
    float (*pPositions)[4];                 // 0x108
    char unk0x110[0x10];
    float (*pForces)[4];                    // 0x120
    char unk0x128[0xA8];
    __m128 vPosition;                       // 0x1D0
    float vRotation[4];                     // 0x1E0
    float vScale[4];                        // 0x1F0
    char unk0x200[0xA4];
    float fPushFactor;                      // 0x2A4
};
template<class T> __forceinline T ReadOnce(const T& r) { const T n = r; for (int nOnce = 1; nOnce; --nOnce) {} return n; }
extern const __m128 g_0000000141659EC0;   // 0x0000000141659EC0
extern const __m128 g_0000000141659E80;   // 0x0000000141659E80

static __forceinline bool IsBad(float f)
{
    union { float f; unsigned int n; } u;
    u.f = f;
    return (u.n & 0x7F800000) == 0x7F800000;
}
static __forceinline __m128 Yzx(__m128 v) { __m128 v_v = v; return _mm_shuffle_ps(v_v, v_v, _MM_SHUFFLE(3, 0, 2, 1)); }
static __forceinline __m128 Cross(__m128 a, __m128 b) { return Yzx(_mm_sub_ps(_mm_mul_ps(Yzx(b), a), _mm_mul_ps(Yzx(a), b))); }
static __forceinline __m128 Splat(__m128 v) { return _mm_shuffle_ps(v, v, 0); }
static __forceinline __m128 Dot3(__m128 a, __m128 b)
{
    __m128 v = _mm_mul_ps(a, b);
    __m128 t = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 1, 2, 1));
    v = _mm_add_ss(v, t);
    t = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    v = _mm_add_ss(v, t);
    return Splat(v);
}
static __forceinline __m128 SetW(__m128 v, __m128 w)
{
    v = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 2, 1, 3));
    v = _mm_move_ss(v, w);
    return _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 2, 1, 3));
}
static __forceinline __m128 RotateInverse(__m128 v, __m128 q)
{
    __m128 t = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(q, q, 0xFF), v), Cross(v, q));
    t = Cross(t, q);
    return _mm_add_ps(_mm_add_ps(t, t), v);
}

// 0x0000000140776910
void sub_0000000140776910(Body_140776910* pBody, const Push_140776910* pPush, long long u2_)
{
    const float fFactor = pBody->fPushFactor;
    if (fFactor == 0.0f || IsBad(pPush->fStrength) || IsBad(fFactor))
        return;
    const __m128 vRotation = _mm_loadu_ps(pBody->vRotation);
    __m128& vOffset = *(__m128*)&u2_; vOffset = _mm_sub_ps(_mm_loadu_ps((const float*)&pPush->vCentre), pBody->vPosition);
    const __m128 vDirection = SetW(_mm_loadu_ps((const float*)&pPush->vDirection), g_0000000141659EC0);
    const int nMode = pPush->nMode;
    const __m128 vStrength = Splat(_mm_set_ss(pPush->fStrength * fFactor / pBody->fMass));
    __m128 vRadius = _mm_div_ps(Splat(_mm_set_ss(pPush->fRadius)), _mm_load_ps(pBody->vScale));
    vRadius = _mm_mul_ps(vRadius, vRadius);
    const __m128 vCentre = _mm_mul_ps(RotateInverse(vOffset, vRotation), _mm_div_ps(_mm_set1_ps(1.0f), _mm_load_ps(pBody->vScale)));
    for (int i = pBody->nFixed; i < pBody->nParticles; ++i)
    {
        const __m128 vTo = _mm_sub_ps(_mm_loadu_ps(pBody->pPositions[i]), vCentre);
        const __m128 vSquare = Dot3(vTo, vTo);
        if (_mm_movemask_ps(_mm_cmpgt_ps(vSquare, vRadius)) == 0xF)
            continue;
        __m128 v;
        if (nMode == 2)
            v = _mm_mul_ps(vTo, _mm_rsqrt_ps(_mm_add_ps(vSquare, g_0000000141659E80)));
        else
            v = vDirection;
        _mm_storeu_ps(pBody->pForces[i], _mm_add_ps(_mm_mul_ps(v, vStrength), *(const __m128*)pBody->pForces[i]));
    }
}
