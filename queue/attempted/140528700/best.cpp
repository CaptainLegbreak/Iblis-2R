union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
    unsigned long long m128_u64[2];
};

union __declspec(intrin_type) __declspec(align(16)) __m128i
{
    char m128i_i8[16];
    long long m128i_i64[2];
};

extern "C" __m128i _mm_cvtsi32_si128(int);
extern "C" __m128 _mm_castsi128_ps(__m128i);
union __declspec(intrin_type) __declspec(align(16)) __m128d
{
    double m128d_f64[2];
    unsigned long long m128d_u64[2];
};

extern "C" float _mm_cvtss_f32(__m128);
extern "C" __m128 _mm_set_ss(float);
extern "C" __m128 _mm_unpacklo_ps(__m128, __m128);
extern "C" __m128d _mm_castps_pd(__m128);
extern "C" void _mm_store_sd(double*, __m128d);

static inline float MaxFloat_140528700()
{
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128(0x7F7FFFFF)));
}

static inline float LowestFloat_140528700()
{
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128(0xFF7FFFFF)));
}

struct Vector_140528700
{
    float fX;                   // 0x00
    float fY;                   // 0x04
    float fZ;                   // 0x08

    Vector_140528700(float fValue)
    {
        _mm_store_sd((double*)&fX, _mm_castps_pd(_mm_unpacklo_ps(_mm_set_ss(fValue), _mm_set_ss(fValue))));
        fZ = fValue;
    }
};

struct Bounds_140528700
{
    Vector_140528700 vMin;      // 0x00
    Vector_140528700 vMax;      // 0x0C

    Bounds_140528700();
};

// Starts the bounds empty: minimum at the largest float, maximum at the lowest.
// 0x0000000140528700
Bounds_140528700::Bounds_140528700()
    : vMin(MaxFloat_140528700()), vMax(LowestFloat_140528700())
{
}
