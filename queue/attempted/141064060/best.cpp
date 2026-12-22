#include <xmmintrin.h>


struct Vec3_141064060
{
    float x;
    float y;
    float z;
};

inline Vec3_141064060 operator-(const Vec3_141064060& a, const Vec3_141064060& b)
{
    Vec3_141064060 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

inline Vec3_141064060 Cross_141064060(const Vec3_141064060& a, const Vec3_141064060& b)
{
    Vec3_141064060 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

inline float Length_141064060(const Vec3_141064060& v)
{
    float fSum = 0.0f;
    fSum += v.x * v.x;
    fSum += v.y * v.y;
    fSum += v.z * v.z;
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(fSum)));
}

struct VertexStream_141064060
{
    const char* pData;              // 0x00
    unsigned int nCount;            // 0x08
    unsigned int nStride;           // 0x0C
};

inline const Vec3_141064060& Vertex_141064060(const VertexStream_141064060* pStream, unsigned int nIndex)
{
    return *(const Vec3_141064060*)(pStream->pData + nIndex * pStream->nStride);
}

// Sums the areas of the indexed triangles: half the length of each triangle's edge cross product.
// 0x0000000141064060
float sub_0000000141064060(const VertexStream_141064060* pVertices, unsigned int nIndexCount, unsigned int nStep,
    const unsigned short* pIndices)
{
    float fTotal = 0.0f;
    for (unsigned int i = 0; i < nIndexCount; i += nStep)
    {
        const unsigned short* pTri = pIndices + i;
        const Vec3_141064060& a = Vertex_141064060(pVertices, pTri[0]);
        fTotal += Length_141064060(Cross_141064060(Vertex_141064060(pVertices, pTri[1]) - a, Vertex_141064060(pVertices, pTri[2]) - a));
    }
    return fTotal * 0.5f;
}
