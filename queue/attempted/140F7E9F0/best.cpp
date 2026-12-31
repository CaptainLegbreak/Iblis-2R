#include <emmintrin.h>

#define LD _mm_load_ps
#define ST _mm_storeu_ps
struct Vec4_140F7E9F0
{
    float x, y, z, w;
};
struct Octave_140F7E9F0
{
    float fFrequency;                       // 0x00
    float fStrength;                        // 0x04
};
struct Noise_140F7E9F0
{
    char a00[0x38];
    unsigned int nOctaves;                  // 0x38
    char aOctaves[4];                       // 0x3C: the octaves, at the next multiple of four

    void sub_0000000140F34480(__m128* pResult, const __m128* pPosition) const;   // 0x0000000140F34480
    Vec4_140F7E9F0 sub_0000000140F7E9F0(const Vec4_140F7E9F0& tPosition) const;

    __forceinline const Octave_140F7E9F0* Octaves() const { return (const Octave_140F7E9F0*)(((unsigned long long)aOctaves + 3) & ~3ull); }
    __forceinline void Sum(float& fSum, const __m128 vPosition) const
    {
        
        const unsigned int n = nOctaves;
        for (unsigned int i = 0; i < n; ++i)
        {
            const Octave_140F7E9F0& t = Octaves()[i];
            const __m128 v = _mm_mul_ps(_mm_load1_ps(&t.fFrequency), vPosition);
            __m128 vNoise;
            sub_0000000140F34480(&vNoise, &v);
            fSum += _mm_cvtss_f32(vNoise) * t.fStrength;
        }
    }
    __forceinline void Sum(float& fSum, const __m128 vPosition, const __m128 vOffset) const
    {
        
        const unsigned int n = nOctaves;
        for (unsigned int i = 0; i < n; ++i)
        {
            const Octave_140F7E9F0& t = Octaves()[i];
            const __m128 v = _mm_add_ps(_mm_mul_ps(_mm_load1_ps(&t.fFrequency), vPosition), vOffset);
            __m128 vNoise;
            sub_0000000140F34480(&vNoise, &v);
            fSum += _mm_cvtss_f32(vNoise) * t.fStrength;
        }
    }
};
// Three sums of noise over the octaves, read at three places that lie far apart.
// 0x0000000140F7E9F0
Vec4_140F7E9F0 Noise_140F7E9F0::sub_0000000140F7E9F0(const Vec4_140F7E9F0& tPosition) const
{
    float x= 0.0f, y= 0.0f, z= 0.0f; Vec4_140F7E9F0 tResult;
    Sum(x, _mm_load_ps(&tPosition.x)); Sum(y, _mm_load_ps(&tPosition.x), _mm_setr_ps(31.416f, 47.853f, 12.793f, 0.0f)); Sum(z, _mm_load_ps(&tPosition.x), _mm_setr_ps(-233.145f, -113.408f, -185.31f, 0.0f));
    _mm_storeu_ps(&tResult.x, _mm_setr_ps(x, y, z, 0.0f));
    return tResult;
}
