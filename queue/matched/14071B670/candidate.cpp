#include <xmmintrin.h>
#include <emmintrin.h>
extern "C" float powf(float fBase, float fExponent);   // 0x00000001415009D0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

typedef void* (*AllocHook_1406FD840)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_1406FD840 g_0000000141E09430;   // 0x0000000141E09430

static inline void* AllocMemory_1406FD840(int nSize)
{
    if (g_0000000141E09430)
        return g_0000000141E09430(nSize, 16, "", 0, "");
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    return pfnAlloc(pAllocator, (long long)nSize, 16);
}

struct BlockAllocator_140723DD0;
void* sub_0000000140727D00(BlockAllocator_140723DD0* pAllocator, int nSize, bool bLarge);   // 0x0000000140727D00

struct dmVec3
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};

struct dmPlane
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
    float w;                                // 0x0C
};

struct dmHalfEdge
{
    unsigned char next;                     // 0x00
    unsigned char twin;                     // 0x01
    unsigned char origin;                   // 0x02
    unsigned char face;                     // 0x03
};

struct dmTransform
{
    __m128 p;                               // 0x00
    __m128 q;                               // 0x10
};

struct dmPolytopeData
{
    dmVec3* m_vertices;                     // 0x00
    dmPlane* m_planes;                      // 0x08
    dmHalfEdge* m_edges;                    // 0x10
    unsigned char* m_faces;                 // 0x18
    dmVec3 m_centroid;                      // 0x20
    int m_vertexCount;                      // 0x2C
    int m_faceCount;                        // 0x30
    int m_edgeCount;                        // 0x34
    float m_volume;                         // 0x38
    float m_area;                           // 0x3C
};

struct dmPolytope
{
    __m128 m_centroid;                      // 0x00
    __m128* m_vertices;                     // 0x10
    __m128* m_planes;                       // 0x18
    unsigned char* m_faces;                 // 0x20
    dmHalfEdge* m_edges;                    // 0x28
    int m_vertexCount;                      // 0x30
    int m_faceCount;                        // 0x34
    int m_edgeCount;                        // 0x38
    float m_volume;                         // 0x3C
    float m_area;                           // 0x40
    float m_radius;                         // 0x44
};

static __forceinline __m128 LoadVec3(const dmVec3* pVector)
{
    const __m128 xy = _mm_castpd_ps(_mm_load_sd((const double*)&pVector->x));
    const __m128 z = _mm_load_ss(&pVector->z);
    return _mm_movelh_ps(xy, z);
}

static __forceinline __m128 Cross(__m128 a, __m128 b)
{
    const __m128 a_yzx = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 b_yzx = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 c = _mm_sub_ps(_mm_mul_ps(a, b_yzx), _mm_mul_ps(a_yzx, b));
    return _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 0, 2, 1));
}

static __forceinline __m128 Rotate(__m128 q, __m128 v)
{
    __m128 t = Cross(q, v);
    const __m128 w = _mm_shuffle_ps(q, q, _MM_SHUFFLE(3, 3, 3, 3));
    t = _mm_add_ps(t, _mm_mul_ps(w, v));
    t = Cross(q, t);
    return _mm_add_ps(v, _mm_add_ps(t, t));
}

static __forceinline __m128 TransformPoint(const dmTransform* xf, const __m128& v)
{
    return _mm_add_ps(Rotate(xf->q, v), xf->p);
}

static __forceinline __m128 Dot3(__m128 a, __m128 b)
{
    __m128 t = _mm_mul_ps(a, b);
    __m128 s = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 1, 2, 1));
    t = _mm_add_ss(t, s);
    s = _mm_shuffle_ps(s, s, _MM_SHUFFLE(1, 1, 1, 1));
    t = _mm_add_ss(t, s);
    return _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
}

static __forceinline __m128 SetW(const __m128& v, const __m128& w)
{
    __m128 t = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 2, 1, 3));
    t = _mm_move_ss(t, w);
    return _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 2, 1, 3));
}

static __forceinline __m128 TransformPlane(const dmTransform* xf, const __m128& plane)
{
    const __m128 n = Rotate(xf->q, plane);
    const __m128 d = _mm_add_ps(Dot3(n, xf->p), _mm_shuffle_ps(plane, plane, _MM_SHUFFLE(3, 3, 3, 3)));
    return SetW(n, d);
}

static __forceinline __m128 SetVec4(float x, float y, float z, float w)
{
    dmPlane v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return *(const __m128*)&v;
}

// Makes a convex shape from its data, scaled and moved into place. Its arrays come from the pool when there is one.
// 0x000000014071B670
void sub_000000014071B670(dmPolytope* pPolytope, const dmPolytopeData* pData, const dmTransform* xf, float fScale, BlockAllocator_140723DD0* pAllocator)
{
    const __m128 scale = _mm_set1_ps(fScale);
    pPolytope->m_centroid = TransformPoint(xf, _mm_mul_ps(scale, LoadVec3(&pData->m_centroid)));
    pPolytope->m_vertexCount = pData->m_vertexCount;
    pPolytope->m_faceCount = pData->m_faceCount;
    pPolytope->m_edgeCount = pData->m_edgeCount;
    pPolytope->m_volume = fScale * fScale * fScale * pData->m_volume;
    pPolytope->m_area = fScale * fScale * pData->m_area;
    pPolytope->m_radius = powf(pPolytope->m_volume * 0.75f / 3.14159274f, 0.333333343f);

    if (pAllocator)
    {
        pPolytope->m_vertices = (__m128*)sub_0000000140727D00(pAllocator, pPolytope->m_vertexCount * (int)sizeof(__m128), false);
        pPolytope->m_planes = (__m128*)sub_0000000140727D00(pAllocator, pPolytope->m_faceCount * (int)sizeof(__m128), false);
        pPolytope->m_faces = (unsigned char*)sub_0000000140727D00(pAllocator, pPolytope->m_faceCount, false);
        pPolytope->m_edges = (dmHalfEdge*)sub_0000000140727D00(pAllocator, pPolytope->m_edgeCount * (int)sizeof(dmHalfEdge), false);
    }
    else
    {
        pPolytope->m_vertices = (__m128*)AllocMemory_1406FD840(pPolytope->m_vertexCount * (int)sizeof(__m128));
        pPolytope->m_planes = (__m128*)AllocMemory_1406FD840(pPolytope->m_faceCount * (int)sizeof(__m128));
        pPolytope->m_faces = (unsigned char*)AllocMemory_1406FD840(pPolytope->m_faceCount);
        pPolytope->m_edges = (dmHalfEdge*)AllocMemory_1406FD840(pPolytope->m_edgeCount * (int)sizeof(dmHalfEdge));
    }

    for (int i = 0; i < pPolytope->m_vertexCount; ++i)
    {
        pPolytope->m_vertices[i] = TransformPoint(xf, _mm_mul_ps(scale, LoadVec3(&pData->m_vertices[i])));
    }

    for (int i = 0; i < pPolytope->m_faceCount; ++i)
    {
        const dmPlane plane = pData->m_planes[i];
        pPolytope->m_planes[i] = TransformPlane(xf, SetVec4(plane.x, plane.y, plane.z, fScale * plane.w));
        pPolytope->m_faces[i] = pData->m_faces[i];
    }

    for (int i = 0; i < pPolytope->m_edgeCount; ++i)
    {
        pPolytope->m_edges[i] = pData->m_edges[i];
    }
}
