union __declspec(intrin_type) __declspec(align(16)) __m128
{
	float m128_f32[4];
};

extern "C" __m128 _mm_set_ss(float fValue);
extern "C" __m128 _mm_setzero_ps();
extern "C" __m128 _mm_load_ss(const float* p);
extern "C" __m128 _mm_rsqrt_ss(__m128 tValue);
extern "C" __m128 _mm_add_ss(__m128 a, __m128 b);
extern "C" __m128 _mm_mul_ss(__m128 a, __m128 b);
extern "C" __m128 _mm_and_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_cmpeq_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_cmpneq_ps(__m128 a, __m128 b);
extern "C" float _mm_cvtss_f32(__m128 tValue);

extern float g_0000000142068548;   // 0x0000000142068548

// Estimated square root: x * rsqrt(x), with infinity kept as infinity and zero kept as zero.
inline float SqrtEst_140F14380(const float* pValue)
{
	__m128 v = _mm_load_ss(pValue);
	__m128 tInf = _mm_and_ps(_mm_cmpeq_ps(_mm_set_ss(g_0000000142068548), v), v);
	__m128 r = _mm_add_ss(_mm_rsqrt_ss(v), tInf);
	__m128 tNonZero = _mm_cmpneq_ps(_mm_setzero_ps(), v);
	r = _mm_and_ps(_mm_mul_ss(r, v), tNonZero);
	return _mm_cvtss_f32(r);
}

struct Vec3_140F14380
{
	float x, y, z;
};

struct Vec4_140F14380
{
	float x, y, z, w;
};

// Writes (y squared, sqrt z, sqrt w) of the input to pOut, the roots estimated, and returns pOut.
// 0x0000000140F14380
Vec3_140F14380* sub_0000000140F14380(Vec3_140F14380* pOut, const Vec4_140F14380* pIn)
{
	pOut->x = pIn->y * pIn->y;
	pOut->y = SqrtEst_140F14380(&pIn->z);
	pOut->z = SqrtEst_140F14380(&pIn->w);
	return pOut;
}
