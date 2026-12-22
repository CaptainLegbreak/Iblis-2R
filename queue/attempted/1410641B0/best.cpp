// Sums the area of an indexed triangle list: half the length of each triangle's edge cross product, stepping through
// the index array by nStep.

struct Vec3_1410641B0
{
    float x, y, z;
};

static inline Vec3_1410641B0 Sub_1410641B0(const Vec3_1410641B0& a, const Vec3_1410641B0& b)
{
    Vec3_1410641B0 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static inline Vec3_1410641B0 Cross_1410641B0(const Vec3_1410641B0& a, const Vec3_1410641B0& b)
{
    Vec3_1410641B0 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - b.z * a.x;
    r.z = b.y * a.x - a.y * b.x;
    return r;
}

#include <xmmintrin.h>

static inline float Length_1410641B0(const Vec3_1410641B0& v)
{
    float fSum = 0.0f;
    fSum += v.x * v.x;
    fSum += v.y * v.y;
    fSum += v.z * v.z;
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(fSum)));
}

struct VertexBuffer_1410641B0
{
    char* pData;                            // 0x00
    char pad08[0x04];
    unsigned int nStride;                   // 0x0C
};

// 0x00000001410641B0
float sub_00000001410641B0(const VertexBuffer_1410641B0* pVertices, unsigned int nIndices, int nStep, const unsigned int* pIndices)
{
    float fArea = 0.0f;
    for (unsigned int i = 0; i < nIndices; i += nStep)
    {
        const Vec3_1410641B0& a = *(const Vec3_1410641B0*)(pVertices->pData + pIndices[i] * pVertices->nStride);
        const Vec3_1410641B0& b = *(const Vec3_1410641B0*)(pVertices->pData + pIndices[i + 1] * pVertices->nStride);
        const Vec3_1410641B0& c = *(const Vec3_1410641B0*)(pVertices->pData + pIndices[i + 2] * pVertices->nStride);
        fArea += Length_1410641B0(Cross_1410641B0(Sub_1410641B0(b, a), Sub_1410641B0(c, a)));
    }
    return fArea * 0.5f;
}
