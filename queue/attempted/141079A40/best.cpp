
static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};
union __declspec(intrin_type) __declspec(align(8)) __m64
{
    unsigned long long m64_u64;
};

extern "C" __m128 _mm_load_ss(const float* p);
extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" void _mm_storeu_ps(float* p, __m128 a);
extern "C" __m128 _mm_shuffle_ps(__m128 a, __m128 b, unsigned int nImm);
extern "C" __m128 _mm_setzero_ps(void);
extern "C" __m128 _mm_loadl_pi(__m128 a, const __m64* p);
extern "C" __m128 _mm_movelh_ps(__m128 a, __m128 b);

struct Vector3x4_0000000141079A40
{
    float a[12];   // three 4-float lanes
};

// Repeats a 1-, 2-, 3- or 4-float source pattern across 12 floats (three 16-byte stores).
// 0x0000000141079A40
Vector3x4_0000000141079A40* sub_0000000141079A40(int nComponents, const float* pSource, Vector3x4_0000000141079A40* pOut)
{
    if (nComponents == 1)
    {
        __m128 v = _mm_load_ss(pSource);
        v = _mm_shuffle_ps(v, v, 0);
        _mm_storeu_ps(&pOut->a[0], v);
        _mm_storeu_ps(&pOut->a[4], v);
        _mm_storeu_ps(&pOut->a[8], v);
        return pOut;
    }
    if (nComponents == 2)
    {
        __m128 v = _mm_loadl_pi(_mm_setzero_ps(), (const __m64*)pSource);
        v = _mm_movelh_ps(v, v);
        _mm_storeu_ps(&pOut->a[0], v);
        _mm_storeu_ps(&pOut->a[4], v);
        _mm_storeu_ps(&pOut->a[8], v);
        return pOut;
    }
    if (nComponents == 3)
    {
        __m128 v = _mm_loadu_ps(pSource);
        __m128 v0 = _mm_shuffle_ps(v, v, 0x24);
        __m128 v1 = _mm_shuffle_ps(v, v, 0x49);
        __m128 v2 = _mm_shuffle_ps(v, v, 0x92);
            // non-original: a loop that vanishes; it only changes how the optimizer orders what is around it
            if (VanishingLoop(1)) *reinterpret_cast<volatile char*>(3) = 0;
        _mm_storeu_ps(&pOut->a[0], v0);
        _mm_storeu_ps(&pOut->a[4], v1);
        _mm_storeu_ps(&pOut->a[8], v2);
        return pOut;
    }
    if (nComponents == 4)
    {
        __m128 v = _mm_loadu_ps(pSource);
        _mm_storeu_ps(&pOut->a[0], v);
        _mm_storeu_ps(&pOut->a[4], v);
        _mm_storeu_ps(&pOut->a[8], v);
    }
    return pOut;
}
