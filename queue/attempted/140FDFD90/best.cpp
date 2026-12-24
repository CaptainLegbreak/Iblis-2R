#include <xmmintrin.h>


struct Vec3_140FDFD90
{
    float x;
    float y;
    float z;
};

inline Vec3_140FDFD90 operator-(const Vec3_140FDFD90& a, const Vec3_140FDFD90& b)
{
    Vec3_140FDFD90 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

inline Vec3_140FDFD90 Cross_140FDFD90(const Vec3_140FDFD90& a, const Vec3_140FDFD90& b)
{
    Vec3_140FDFD90 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

inline float Length_140FDFD90(const Vec3_140FDFD90& v)
{
    float fSum = 0.0f;
    fSum += v.x * v.x;
    fSum += v.y * v.y;
    fSum += v.z * v.z;
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(fSum)));
}

struct VertexStream_140FDFD90
{
    const char* pData;              // 0x00
    unsigned int nCount;            // 0x08
    unsigned int nStride;           // 0x0C
};

inline const Vec3_140FDFD90& Vertex_140FDFD90(const VertexStream_140FDFD90* pStream, unsigned int nIndex)
{
    return *(const Vec3_140FDFD90*)(pStream->pData + nIndex * pStream->nStride);
}

// Sums the areas of the indexed triangles: half the length of each triangle's edge cross product.
// 0x0000000140FDFD90
float sub_0000000140FDFD90(const VertexStream_140FDFD90* pVertices, unsigned int nIndexCount, unsigned int nStep,
    const unsigned short* pIndices)
{
    float fTotal = 0.0f;
    for (unsigned int i = 0; i < nIndexCount; i += nStep)
    {
        const unsigned short* pTri = pIndices + i;
        const Vec3_140FDFD90& a = Vertex_140FDFD90(pVertices, pTri[0]);
        fTotal += Length_140FDFD90(Cross_140FDFD90(Vertex_140FDFD90(pVertices, pTri[1]) - a, Vertex_140FDFD90(pVertices, pTri[2]) - a));
    }
    return fTotal * 0.5f;
}
