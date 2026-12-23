#include <xmmintrin.h>

struct Vector2_1410CD970
{
    float x;
    float y;

    float& operator[](int i) { return (&x)[i]; }
    const float& operator[](int i) const { return (&x)[i]; }
};
inline Vector2_1410CD970 operator+(const Vector2_1410CD970& a, const Vector2_1410CD970& b) { Vector2_1410CD970 r; for (int i = 0; i < 2; ++i) r[i] = a[i] + b[i]; return r; } 
inline Vector2_1410CD970 operator-(const Vector2_1410CD970& a, const Vector2_1410CD970& b) { Vector2_1410CD970 r; r.x = a.x - b.x; r.y = a.y - b.y; return r; } 
inline Vector2_1410CD970 operator*(const Vector2_1410CD970& a, float f) { Vector2_1410CD970 r; for (int i = 0; i < 2; ++i) r[i] = a[i] * f; return r; } 


struct Vector4_1410CF0D0
{
    float a[4];

    Vector4_1410CF0D0();   // 0x00000001403264A0
    Vector4_1410CF0D0(float fX, float fY, float fZ, float fW) { __m128 v; v.m128_f32[0] = fX; v.m128_f32[1] = fY; v.m128_f32[2] = fZ; v.m128_f32[3] = fW; _mm_storeu_ps((float*)this, v); }
    Vector4_1410CF0D0(const Vector2_1410CD970& p, const Vector2_1410CD970& q) { __m128 v; v.m128_f32[0] = p.x; v.m128_f32[1] = p.y; v.m128_f32[2] = q.x; v.m128_f32[3] = q.y; _mm_storeu_ps(a, v); }
    void Set(float fX, float fY, float fZ, float fW) { __m128 v; v.m128_f32[0] = fX; v.m128_f32[1] = fY; v.m128_f32[2] = fZ; v.m128_f32[3] = fW; _mm_storeu_ps((float*)this, v); }
    
};

// An axis-aligned box: its centre twice (x, y, x, y) and its half extents twice.
struct Box_1410CD970
{
    float vCenter[4];
    float vExtents[4];
};

bool sub_00000001410CD970(const Vector2_1410CD970* pA, const Vector2_1410CD970* pB, const Vector2_1410CD970* pC, const Box_1410CD970* pBox);   // 0x00000001410CD970

struct Rect_1410CF0D0
{
    Vector2_1410CD970 vMin;
    Vector2_1410CD970 vMax;

    Vector2_1410CD970 Center() const { return (vMin + vMax) * 0.5f; }
    Vector2_1410CD970 Extents() const { return (vMax - vMin) * 0.5f; }
};

// Triangle entries: the low 24 bits are the first index, the top four bits the tiles that show the triangle.
struct Triangles_1410CF0D0
{
    unsigned int* pData;            // 0x00
    unsigned int nCount;            // 0x08
};

struct Vertices_1410CF0D0
{
    const Vector2_1410CD970* pData; // 0x00
};

// Tests each triangle against four tiles, marks the tiles it touches in bits 24 to 27 of its entry, and counts the triangles per tile.
// 0x00000001410CF0D0
void sub_00000001410CF0D0(const Rect_1410CF0D0* pTiles, const unsigned short* pIndices, Triangles_1410CF0D0* pTriangles, const Vertices_1410CF0D0* pVertices, unsigned int nListMask, unsigned int* pCounts)
{
    Vector4_1410CF0D0 aBoxes[4][2];
    for (int i = 0; i < 4; ++i)
    {
        const Rect_1410CF0D0& r = pTiles[i];
        const Vector2_1410CD970 vC = (r.vMin + r.vMax) * 0.5f; const Vector2_1410CD970 vE = (r.vMax - r.vMin) * 0.5f;
        aBoxes[i][0] = Vector4_1410CF0D0(vC.x, vC.y, vC.x, vC.y);
        aBoxes[i][1] = Vector4_1410CF0D0(vE.x, vE.y, vE.x, vE.y);
    }
    for (unsigned int t = 0; t < pTriangles->nCount; ++t)
    {
        unsigned int nFirst = pTriangles->pData[t] & 0xF0FFFFFF;
        unsigned int nIndex = nFirst + ((nFirst * 2) & nListMask);
        const Vector2_1410CD970* pA = &pVertices->pData[pIndices[nIndex]];
        const Vector2_1410CD970* pB = &pVertices->pData[pIndices[nIndex + 1]];
        const Vector2_1410CD970* pC = &pVertices->pData[pIndices[nIndex + 2]];
        unsigned int nMask = 0;
        for (unsigned int i = 0; i < 4; ++i)
        {
            unsigned int nHit = sub_00000001410CD970(pA, pB, pC, (const Box_1410CD970*)aBoxes[i]);
            pCounts[i] += nHit;
            nMask |= nHit << (i + 24);
        }
        pTriangles->pData[t] = nFirst | nMask;
    }
}
