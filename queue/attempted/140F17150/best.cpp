// Estimated arc cosine of the input's x (clamped to [-1, 1]) by a cubic approximation times sqrt(1 - |x|), mirrored
// for negative x; writes (result, 0, 0, 0) to pOut and returns it.
union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};

extern "C" __m128 _mm_set_ss(float fValue);
extern "C" __m128 _mm_setzero_ps();
extern "C" __m128 _mm_rsqrt_ss(__m128 tValue);
extern "C" __m128 _mm_add_ss(__m128 a, __m128 b);
extern "C" __m128 _mm_sub_ss(__m128 a, __m128 b);
extern "C" __m128 _mm_mul_ss(__m128 a, __m128 b);
extern "C" __m128 _mm_min_ss(__m128 a, __m128 b);
extern "C" __m128 _mm_and_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_cmpeq_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_cmpneq_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_move_ss(__m128 a, __m128 b);
extern "C" float _mm_cvtss_f32(__m128 tValue);
extern "C" int _mm_ucomige_ss(__m128 a, __m128 b);
extern "C" __m128 _mm_loadu_ps(const float* p);

extern float g_0000000142068548;   // 0x0000000142068548
extern "C" double fabs(double);
#pragma intrinsic(fabs)

// The verified absolute-value helper, defined here (static, never inlined) so its few clobbered registers are known.
__declspec(noinline)
// 0x00000001400C7050
static float sub_00000001400C7050(float f)
{
    return (float)fabs(f);
}

// Estimated square root: x * rsqrt(x), with infinity kept as infinity and zero kept as zero.
inline __m128 SqrtEst_140F17150(__m128 v)
{
    __m128 tInf = _mm_and_ps(_mm_cmpeq_ps(_mm_set_ss(g_0000000142068548), v), v);
    __m128 r = _mm_add_ss(_mm_rsqrt_ss(v), tInf);
    __m128 tNonZero = _mm_cmpneq_ps(v, _mm_setzero_ps());
    return _mm_and_ps(_mm_mul_ss(r, v), tNonZero);
}

struct Vec4_140F17150
{
    float x, y, z, w;
};

// 0x0000000140F17150
Vec4_140F17150* sub_0000000140F17150(Vec4_140F17150* pOut, const Vec4_140F17150* pIn)
{
    __m128 V = _mm_loadu_ps(&pIn->x);
    float x = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(sub_00000001400C7050(_mm_cvtss_f32(V))), _mm_set_ss(1.0f)));
    __m128 tRoot = SqrtEst_140F17150(_mm_set_ss(1.0f - x));
    float fResult = _mm_cvtss_f32(tRoot) * (((0.07477369904518127f - x * 0.018823599442839622f) * x - 0.2125328928232193f) * x + 1.570796012878418f);
    if (!_mm_ucomige_ss(V, _mm_setzero_ps()))
        fResult = 3.1415927410125732f - fResult;
    *(__m128*)pOut = _mm_move_ss(_mm_setzero_ps(), _mm_set_ss(fResult));
    return pOut;
}
