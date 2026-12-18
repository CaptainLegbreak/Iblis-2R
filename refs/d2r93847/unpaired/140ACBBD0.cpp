// The bit cast goes through SSE intrinsics (movd), declared here as <emmintrin.h> does: no system headers are available.
union __m128i_s { char c[16]; } ;
typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; unsigned long long m128_u64[2]; } __m128;
typedef union __declspec(intrin_type) __declspec(align(16)) __m128i { char m128i_i8[16]; long long m128i_i64[2]; } __m128i;
extern "C" __m128i _mm_cvtsi32_si128(int);
extern "C" __m128 _mm_castsi128_ps(__m128i);
extern "C" float _mm_cvtss_f32(__m128);

unsigned int sub_0000000140C06410(void* pGenerator);   // 0x0000000140C06410

// A uniform float in [0, 1): random mantissa bits under the exponent of 1.0, minus 1.0.
// 0x0000000140ACBBD0
float sub_0000000140ACBBD0(char* pObject)
{
    unsigned int nBits = (sub_0000000140C06410(pObject + 0x18) & 0x7FFFFF) | 0x3F800000;
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128((int)nBits))) - 1.0f;
}
