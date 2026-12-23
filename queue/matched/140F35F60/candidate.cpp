#include <intrin.h>
#include <malloc.h>
#include <string.h>

// A run of elements in memory: where it starts, its size (elements times stride, or a count) and the stride.
struct Stream_140F35F60
{
    void* pData;                // 0x00
    unsigned int nCount;        // 0x08
    unsigned int nStride;       // 0x0C

    Stream_140F35F60() {}
    Stream_140F35F60(void* pData_, unsigned int nCount_, unsigned int nStride_) : pData(pData_), nCount(nCount_), nStride(nStride_) {}

    bool IsValid() const { return pData && nCount; }
    void* At(unsigned int nIndex) const { return (char*)pData + nIndex * nStride; }
    unsigned int ByteSize() const { return nStride ? nStride * nCount : 12; }
};

// A stream as the normals function takes it: the address as a number.
struct Span_140F326B0
{
    unsigned long long nData;
    unsigned int nCount;
    unsigned int nStride;
};

struct Skinner_140F35F60;
struct Job_140F35F60
{
    char pad00[0x18];
    Stream_140F35F60 tPositions;        // 0x18
    Stream_140F35F60 tJoints;           // 0x28
    Stream_140F35F60 tWeights;          // 0x38
    Stream_140F35F60 tLengths;          // 0x48
    Stream_140F35F60 tNormals;          // 0x58
};

void sub_0000000140F36640(Skinner_140F35F60* pThis, const Job_140F35F60* pJob, unsigned int nFirst, unsigned int nCount, Stream_140F35F60* pOut);   // 0x0000000140F36640
void sub_0000000140F37840(Skinner_140F35F60* pThis, const Job_140F35F60* pJob, unsigned int nFirst, unsigned int nCount, Stream_140F35F60* pOut);   // 0x0000000140F37840
void sub_0000000140F38860(Skinner_140F35F60* pThis, const Job_140F35F60* pJob, unsigned int nFirst, unsigned int nCount, Stream_140F35F60* pOut);   // 0x0000000140F38860
void sub_0000000140F2F4D0(const Span_140F326B0& tSource, const Span_140F326B0& tTarget);   // 0x0000000140F2F4D0

// Moves a range of quads with the joints and weights the job gives.
inline void Skin_140F35F60(Skinner_140F35F60* pThis, const Job_140F35F60* pJob, unsigned int nFirst, unsigned int nCount, Stream_140F35F60* pOut)
{
    if (pJob->tJoints.IsValid() && pJob->tWeights.IsValid())
        sub_0000000140F36640(pThis, pJob, nFirst, nCount, pOut);
    else if (pJob->tJoints.IsValid())
        sub_0000000140F37840(pThis, pJob, nFirst, nCount, pOut);
    else
        sub_0000000140F38860(pThis, pJob, nFirst, nCount, pOut);
}

// Three vectors of four components each.
struct Vec3x4_140F35F60
{
    __m128 x, y, z;
};

// One over a, refined once; a zero stays as the estimate gives it.
inline __m128 Reciprocal_140F35F60(__m128 vA, const __m128& vZero)
{
    __m128 vFirst = _mm_rcp_ps(vA);
    const __m128& vEstimate = vFirst;
    __m128 vResult;
    vResult = _mm_sub_ps(_mm_add_ps(vEstimate, vEstimate), _mm_and_ps(_mm_and_ps(_mm_cmpneq_ps(vA, vZero), _mm_cmpneq_ps(vEstimate, vZero)), _mm_mul_ps(_mm_mul_ps(vA, vEstimate), vEstimate)));
    return vResult;
}

// Turns four vectors into their x, y and z components.
inline void Transpose_140F35F60(const __m128i& a, const __m128i& b, const __m128i& c, const __m128i& d, __m128& vX, __m128& vY, __m128& vZ)
{
    __m128 vLoA = _mm_castsi128_ps(_mm_unpacklo_epi32(a, b));
    __m128 vHiA = _mm_castsi128_ps(_mm_unpackhi_epi32(a, b));
    __m128 vLoB = _mm_castsi128_ps(_mm_unpacklo_epi32(c, d));
    __m128 vHiB = _mm_castsi128_ps(_mm_unpackhi_epi32(c, d));
    vX = _mm_movelh_ps(vLoA, vLoB);
    vY = _mm_movehl_ps(vLoB, vLoA);
    vZ = _mm_movelh_ps(vHiA, vHiB);
}

inline __m128 LengthSquared_140F35F60(const Vec3x4_140F35F60& v)
{
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(v.x, v.x), _mm_mul_ps(v.y, v.y)), _mm_mul_ps(v.z, v.z));
}

// Writes, for every quad, how long its first two edges are against its last two.
inline void EdgeRatios_140F35F60(const Stream_140F35F60& tQuads, void* pTarget)
{
    float* pOut = (float*)pTarget;
    const float* pIn = (const float*)tQuads.pData;
    const float* pEnd = (const float*)((const char*)pIn + tQuads.ByteSize());
    __m128 vZero = _mm_setzero_ps();
    __m128 vHigh = _mm_castsi128_ps(_mm_set_epi32(-1, -1, 0, 0));
    __m128 vLow = _mm_xor_ps(_mm_castsi128_ps(_mm_set1_epi32(-1)), vHigh);
    while (pIn < pEnd)
    {
        __m128 v1 = _mm_load_ps(pIn + 4);
        __m128 v2 = _mm_load_ps(pIn + 8);
        __m128 v3 = _mm_load_ps(pIn + 12);
        __m128 a = _mm_sub_ps(v3, v1);
        __m128 b = _mm_sub_ps(v3, v2);
        __m128 c = _mm_sub_ps(v2, _mm_load_ps(pIn));
        __m128 d = _mm_sub_ps(v1, _mm_load_ps(pIn));
        pIn += 16;
        Vec3x4_140F35F60 v;
        Transpose_140F35F60(_mm_castps_si128(a), _mm_castps_si128(b), _mm_castps_si128(c), _mm_castps_si128(d), v.x, v.y, v.z);
        __m128 vLength = _mm_sqrt_ps(LengthSquared_140F35F60(v));
        __m128 vInverse = Reciprocal_140F35F60(vLength, vZero);
        __m128 vRatio = _mm_mul_ps(_mm_movehl_ps(vInverse, vInverse), _mm_movelh_ps(vLength, vLength));
        _mm_stream_ps(pOut, _mm_and_ps(vRatio, vHigh));
        _mm_stream_ps(pOut + 4, _mm_and_ps(vRatio, vLow));
        pOut += 8;
    }
}

// Moves the job's quads into its position stream; with a length or normal stream they go through a buffer of 64 quads
// and the extra streams are worked out from it.
// 0x0000000140F35F60
void sub_0000000140F35F60(Skinner_140F35F60* pThis, const Job_140F35F60* pJob, unsigned int nFirst, unsigned int nCount)
{
    if (pJob->tLengths.IsValid() || pJob->tNormals.IsValid())
    {
        void* pBuffer = (void*)(((unsigned long long)_alloca(0x1400 + 0xF) + 0xF) & ~0xFull);
        unsigned int nEnd = nCount + nFirst;
        while (nFirst < nEnd)
        {
            unsigned int nBatch = nEnd - nFirst; if (nBatch > 64) nBatch = 64;
            unsigned int nVertex = nFirst * 4;
            unsigned int nVertices = nBatch * 4;
            Stream_140F35F60 tOut;
            tOut.pData = pBuffer;
            tOut.nCount = nVertices;
            tOut.nStride = 16;
            Skin_140F35F60(pThis, pJob, nFirst, nBatch, &tOut);
            if (pJob->tLengths.IsValid())
                EdgeRatios_140F35F60(tOut, pJob->tLengths.At(nVertex));
            else if (pJob->tNormals.IsValid())
            {
                Span_140F326B0 tTarget = { (unsigned long long)pJob->tNormals.At(nVertex), nVertices, pJob->tNormals.nStride };
                Span_140F326B0 tSource = { (unsigned long long)tOut.pData, tOut.nCount, tOut.nStride };
                sub_0000000140F2F4D0(tSource, tTarget);
            }
            memcpy(pJob->tPositions.At(nVertex), tOut.pData, tOut.ByteSize());
            nFirst += nBatch;
        }
    }
    else
    {
        Stream_140F35F60 tOut;
        tOut.pData = (char*)pJob->tPositions.pData + nFirst * pJob->tPositions.nStride * 4;
        tOut.nStride = pJob->tPositions.nStride;
        tOut.nCount = nCount * 4;
        Skin_140F35F60(pThis, pJob, nFirst, nCount, &tOut);
    }
}
