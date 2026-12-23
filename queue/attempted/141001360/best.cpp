// The noise at a point and at two offset points, summed over the octaves, up to four octaves in one call.
#include <emmintrin.h>

extern const __m128 g_00000001416CEAD0;   // 0x00000001416CEAD0
extern const unsigned int g_00000001416D0630[];   // 0x00000001416D0630

__forceinline __m128 Add(__m128 a, __m128 b) { return _mm_add_ps(a, b); }
__forceinline __m128 Sub(__m128 a, __m128 b) { return _mm_sub_ps(a, b); }
__forceinline __m128 Mul(__m128 a, __m128 b) { return _mm_mul_ps(a, b); }
__forceinline __m128 And(__m128 a, __m128 b) { return _mm_and_ps(a, b); }
__forceinline __m128 Less(__m128 a, __m128 b) { return _mm_cmplt_ps(a, b); }
__forceinline __m128i AddI(__m128i a, __m128i b) { return _mm_add_epi32(a, b); }
__forceinline __m128 AsF(__m128i a) { return _mm_castsi128_ps(a); }
__forceinline __m128i AsI(__m128 a) { return _mm_castps_si128(a); }
struct Vector4_141001360
{
    __m128 v;
    __forceinline __m128 Get() const { return v; }

    Vector4_141001360();   // 0x00000001403264A0
};

struct Cell_141001360
{
    float aFraction[4];                             // 0x00
    int aCell[4];                                   // 0x10

    Cell_141001360();   // 0x00000001403264A0
    ~Cell_141001360();   // 0x000000014005F410

    __forceinline void Set(__m128 v, __m128i vMask)
    {
        const __m128i vWhole = _mm_cvttps_epi32(v);
        const __m128 vFloor = _mm_cvtepi32_ps(vWhole);
        const __m128 vBelow = _mm_cmplt_ps(v, vFloor);
        const __m128 vStep = _mm_and_ps(AsF(AsI(_mm_set1_ps(1.0f))), vBelow);
        const __m128 vCellF = _mm_castsi128_ps(_mm_add_epi32(_mm_castps_si128(vBelow), vWhole));
        const __m128 vFraction = _mm_add_ps(_mm_sub_ps(v, vFloor), vStep);
        _mm_storeu_ps(aFraction, vFraction); _mm_storeu_ps((float*)aCell, _mm_and_ps(AsF(vMask), vCellF));
    }
};

struct Cells_141001360
{
    Cell_141001360* pData;                    // 0x00
    unsigned int nCount;                            // 0x08
};

struct Values_141001360
{
    Vector4_141001360* pData;                       // 0x00
    unsigned int nCount;                            // 0x08
};

void sub_0000000140FB9610(const unsigned int* pTable, const float* pValues, const Cells_141001360& tCells, const Values_141001360& tValues);   // 0x0000000140FB9610

struct Octave_141001360
{
    float fFrequency;                               // 0x00
    float fAmplitude;                               // 0x04
};

struct Noise_141001360
{
    char aPad00[8];
    const float* pValues;                           // 0x08
    char aPad10[0x28];                              // 0x10
    unsigned int nOctaves;                          // 0x38
    char aOctaves[1];                               // 0x3C, octaves from the first aligned address

    const Octave_141001360* Octaves() const { return (const Octave_141001360*)(((unsigned long long)aOctaves + 3) & ~3ull); }

    void sub_0000000141001360(const float* pPoint, float* pX, float* pY, float* pZ) const;
};

struct Constants_141001360
{
    __m128i vMask;
    __m128 vOffsetY;
    __m128 vOffsetZ;
};

// 0x0000000141001360
void Noise_141001360::sub_0000000141001360(const float* pPoint, float* pX, float* pY, float* pZ) const
{
    Cell_141001360 aCells[4][3];
    Vector4_141001360 aValues[4][3];
    unsigned int nLeft = nOctaves; unsigned int nBase = 0;
    _mm_storeu_ps(pX, _mm_setzero_ps());
    _mm_storeu_ps(pY, _mm_setzero_ps());
    _mm_storeu_ps(pZ, _mm_setzero_ps());
    
    static const Constants_141001360 s_tConstants = { _mm_set1_epi32(0xFF), _mm_setr_ps(31.416f, 47.853f, 12.793f, 0.0f), _mm_setr_ps(-233.145f, -113.408f, -185.31f, 0.0f) };
    
    const __m128i vMask = s_tConstants.vMask; const __m128i vOffsetYi = *(const __m128i*)&s_tConstants.vOffsetY; const __m128i vOffsetZi = *(const __m128i*)&s_tConstants.vOffsetZ;
    
    while (nLeft)
    {
        unsigned int nBatch; Cells_141001360 tCells; tCells.pData = aCells[0]; Values_141001360 tValues; if (nLeft > 4) { nBatch = 4; tCells.nCount = nBatch * 3; tValues.pData = aValues[0]; tValues.nCount = nBatch * 3; } else { nBatch = nLeft; tCells.nCount = nBatch * 3; tValues.pData = aValues[0]; tValues.nCount = nBatch * 3; } 
        for (unsigned int i = 0; i < nBatch; ++i)
        {
            Cell_141001360* p = aCells[i]; const float f = Octaves()[nBase + i].fFrequency; p[0].Set(_mm_mul_ps(_mm_set1_ps(f), _mm_loadu_ps(pPoint)), vMask); p[1].Set(_mm_add_ps(AsF(vOffsetYi), _mm_mul_ps(_mm_set1_ps(f), _mm_loadu_ps(pPoint))), vMask); p[2].Set(_mm_add_ps(AsF(vOffsetZi), _mm_mul_ps(_mm_set1_ps(f), _mm_loadu_ps(pPoint))), vMask);
        }
        sub_0000000140FB9610(g_00000001416D0630, this->pValues, tCells, tValues);
        __m128 vX = _mm_loadu_ps(pX); __m128 vY = _mm_loadu_ps(pY); __m128 vZ = _mm_loadu_ps(pZ);const Vector4_141001360* p = aValues[0]; for (unsigned int i = 0; i < nBatch; ++i) { const float f = Octaves()[nBase].fAmplitude; ++nBase; vX = _mm_add_ps(vX, _mm_mul_ps(_mm_set1_ps(f), p[0].v)); vY = _mm_add_ps(vY, _mm_mul_ps(_mm_set1_ps(f), p[1].v)); vZ = _mm_add_ps(vZ, _mm_mul_ps(_mm_set1_ps(f), p[2].v)); p += 3; }_mm_storeu_ps(pX, vX); _mm_storeu_ps(pY, vY); _mm_storeu_ps(pZ, vZ);
        nLeft -= nBatch;
    } 
}
