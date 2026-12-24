// Sums the area of an indexed triangle list: half the length of each triangle's edge cross product, stepping through
// the index array by nStep.

struct Vec3_140FDFEE0
{
    float x, y, z;
};

static inline Vec3_140FDFEE0 Sub_140FDFEE0(const Vec3_140FDFEE0& a, const Vec3_140FDFEE0& b)
{
    Vec3_140FDFEE0 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static inline Vec3_140FDFEE0 Cross_140FDFEE0(const Vec3_140FDFEE0& a, const Vec3_140FDFEE0& b)
{
    Vec3_140FDFEE0 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - b.z * a.x;
    r.z = b.y * a.x - a.y * b.x;
    return r;
}

#include <xmmintrin.h>

static inline float Length_140FDFEE0(const Vec3_140FDFEE0& v)
{
    float fSum = 0.0f;
    fSum += v.x * v.x;
    fSum += v.y * v.y;
    fSum += v.z * v.z;
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(fSum)));
}

struct VertexBuffer_140FDFEE0
{
    char* pData;                            // 0x00
    char pad08[0x04];
    unsigned int nStride;                   // 0x0C
};

// 0x0000000140FDFEE0
float sub_0000000140FDFEE0(const VertexBuffer_140FDFEE0* pVertices, unsigned int nIndices, int nStep, const unsigned int* pIndices)
{
    float fArea = 0.0f;
    for (unsigned int i = 0; i < nIndices; i += nStep)
    {
        const Vec3_140FDFEE0& a = *(const Vec3_140FDFEE0*)(pVertices->pData + pIndices[i] * pVertices->nStride);
        const Vec3_140FDFEE0& b = *(const Vec3_140FDFEE0*)(pVertices->pData + pIndices[i + 1] * pVertices->nStride);
        const Vec3_140FDFEE0& c = *(const Vec3_140FDFEE0*)(pVertices->pData + pIndices[i + 2] * pVertices->nStride);
        fArea += Length_140FDFEE0(Cross_140FDFEE0(Sub_140FDFEE0(b, a), Sub_140FDFEE0(c, a)));
    }
    return fArea * 0.5f;
}
