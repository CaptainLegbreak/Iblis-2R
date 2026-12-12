typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; } __m128;
typedef union __declspec(intrin_type) __declspec(align(16)) __m128i { int m128i_i32[4]; } __m128i;

extern "C" __m128i _mm_add_epi32(__m128i a, __m128i b);
extern "C" __m128 _mm_castsi128_ps(__m128i v);
extern "C" __m128i _mm_castps_si128(__m128 v);
extern "C" __m128 _mm_load_ps(const float* pWhere);
extern "C" void _mm_storeu_ps(float* pWhere, __m128 v);

struct __declspec(align(16)) Float4_140F1C1B0
{
    float a[4];
};
extern const Float4_140F1C1B0 g_00000001416CEE20;   // 0x00000001416CEE20
extern const __m128i g_00000001416CEE40;   // 0x00000001416CEE40
extern const __m128i g_00000001416CEE50;   // 0x00000001416CEE50

struct FloatArray_140F1C1B0
{
    float* pData;   // 0x00
};

// 0x0000000140F1C1B0
void sub_0000000140F1C1B0(void* pThis, FloatArray_140F1C1B0* pArray)
{
    __m128i vFirst = _mm_castps_si128(_mm_load_ps(g_00000001416CEE20.a));
    __m128i vSecond = _mm_add_epi32(vFirst, g_00000001416CEE40);
    __m128i vThird = _mm_add_epi32(vFirst, g_00000001416CEE50);
    _mm_storeu_ps(pArray->pData, _mm_castsi128_ps(vFirst));
    _mm_storeu_ps(pArray->pData + 4, _mm_castsi128_ps(vSecond));
    _mm_storeu_ps(pArray->pData + 8, _mm_castsi128_ps(vThird));
}
