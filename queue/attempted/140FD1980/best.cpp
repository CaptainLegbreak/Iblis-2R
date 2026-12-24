#include <xmmintrin.h>

extern const __m128 g_0000000141737BD0;   // 0x0000000141737BD0

struct Shell_140FD1980
{
    char pad0[0x60];        // 0x00
    float fOuterRadius;     // 0x60
};

struct Transform_140FD1980
{
    char pad0[0x30];
    float aTranslation[4];  // 0x30
};

// A strided array of four-float vectors (a zero stride means one 16-byte element).
struct VectorStream_140FD1980
{
    char* pData;                // 0x00
    unsigned int nCount;        // 0x08
    unsigned int nStride;       // 0x0C
};

// For every input point, writes the offset to the nearest point of the sphere (xyz) and the signed distance to
// its surface (w); a point at the centre gets a fixed upward offset. Always succeeds.
// 0x0000000140FD1980
bool sub_0000000140FD1980(const Shell_140FD1980* pShell, const Transform_140FD1980* pTransform,
                          const VectorStream_140FD1980* pPoints, VectorStream_140FD1980* pResults)
{
    const unsigned int nPointStride = pPoints->nStride;
    const char* pPoint = pPoints->pData;
    char* pResult = pResults->pData;
    const unsigned int nSize = pResults->nStride ? pResults->nStride * pResults->nCount : 16;
    const __m128 vRadius = _mm_set_ss(pShell->fOuterRadius);
    const __m128 vUp = _mm_unpacklo_ps(_mm_setzero_ps(), vRadius);
    const __m128 vCentre = _mm_loadu_ps(pTransform->aTranslation);
    const __m128 vEpsilon = g_0000000141737BD0;
    for (char* pEnd = pResult + nSize; pResult < pEnd; pResult += 16)
    {
        const __m128 vPosition = _mm_loadu_ps(reinterpret_cast<const float*>(pPoint));
        pPoint += nPointStride;
        const __m128 vDelta = _mm_sub_ps(vCentre, vPosition);
        const __m128 vSquared = _mm_mul_ps(vDelta, vDelta);
        const __m128 vDot = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(vSquared, vSquared, 0x55), _mm_shuffle_ps(vSquared, vSquared, 0x00)),
                                       _mm_shuffle_ps(vSquared, vSquared, 0xAA));
        const __m128 vLength = _mm_sqrt_ps(vDot);
        __m128 vDistance = _mm_sub_ss(vLength, vRadius);
        const __m128 vScale = _mm_div_ss(vDistance, vLength);
        const __m128 vNearZero = _mm_cmplt_ps(vLength, vEpsilon);
        const __m128 vOffset = _mm_mul_ps(_mm_shuffle_ps(vScale, vScale, 0x00), vDelta);
        __m128 vOut = _mm_or_ps(_mm_and_ps(vNearZero, vUp), _mm_andnot_ps(vNearZero, vOffset));
        vDistance = _mm_shuffle_ps(vDistance, vOut, 0xE4);
        vOut = _mm_shuffle_ps(vOut, vDistance, 0x24);
        _mm_storeu_ps(reinterpret_cast<float*>(pResult), vOut);
    }
    return true;
}
