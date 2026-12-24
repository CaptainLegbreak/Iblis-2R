// Marks, in the top bits of each entry of a list of triangles, which of four rectangles the triangle touches, and counts them.
#include <xmmintrin.h>
struct Box_1410496A0
{
    float a[4];
};
void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
struct Vector2_1410496A0
{
    float x, y;
};
bool sub_00000001410496A0(const Vector2_1410496A0* pA, const Vector2_1410496A0* pB, const Vector2_1410496A0* pC, const Box_1410496A0* pBox);   // 0x00000001410496A0

// A four float vector; its empty constructor is a function of its own.
struct Vector_14104AE00
{
    __m128 v;

    __forceinline Vector_14104AE00() { sub_00000001402DCFB0(this); }
};
struct Rect_14104AE00
{
    float x0, y0, x1, y1;
};
struct List_14104AE00
{
    unsigned int* pEntries;                 // 0x00
    unsigned int nCount;                    // 0x08
};

struct V2
{
    float x, y;
    V2() {}
    V2(float x_, float y_) : x(x_), y(y_) {}
    V2(const V2& t) : x(t.x), y(t.y) {}
    V2 operator+(const V2& t) const { return V2(x + t.x, y + t.y); }
    V2 operator-(const V2& t) const { return V2(x - t.x, y - t.y); }
    V2 operator*(float f) const { return V2(x * f, y * f); }
};
struct Box_14104AE00
{
    V2 tMin, tMax;
};
struct Four_14104AE00
{
    float a[4];
    Four_14104AE00() {}
    Four_14104AE00(const V2& p, const V2& q) { a[0] = p.x; a[1] = p.y; a[2] = q.x; a[3] = q.y; }
};

// 0x000000014104AE00
void sub_000000014104AE00(const Rect_14104AE00* pRects, const unsigned short* pIndices, List_14104AE00* pList, const Vector2_1410496A0* const* ppVertices, unsigned int nMask, int* pCounts)
{
    Vector_14104AE00 aBoxes[4][2];
    const Box_14104AE00* const pBoxes = (const Box_14104AE00*)pRects;
    for (unsigned int i = 0; i < 4; ++i)
    {
        for (int nOnce = 1; nOnce; --nOnce) {}   // non-original, no code: keeps the compiler from unrolling this loop
        const V2 tCentre = (pBoxes[i].tMin + pBoxes[i].tMax) * 0.5f;
        const V2 tHalf = (pBoxes[i].tMax - pBoxes[i].tMin) * 0.5f;
        *(Four_14104AE00*)&aBoxes[i][0] = Four_14104AE00(tCentre, tCentre);
        *(Four_14104AE00*)&aBoxes[i][1] = Four_14104AE00(tHalf, tHalf);
    }
    for (unsigned int i = 0; i < pList->nCount; ++i)
    {
        const unsigned int nEntry = pList->pEntries[i] & 0xF0FFFFFF;
        const unsigned int nFirst = ((nEntry * 2) & nMask) + nEntry;
        const Vector2_1410496A0* const pVertices = *ppVertices;
        const Vector2_1410496A0* const p0 = &pVertices[pIndices[nFirst]];
        const Vector2_1410496A0* const p1 = &pVertices[pIndices[nFirst + 1]];
        const Vector2_1410496A0* const p2 = &pVertices[pIndices[nFirst + 2]];
        unsigned int nBits = 0;
        for (unsigned int j = 0; j < 4; ++j)
        {
            const unsigned int bHit = sub_00000001410496A0(p0, p1, p2, (const Box_1410496A0*)aBoxes[j]);
            pCounts[j] += bHit;
            nBits |= bHit << (j + 24);
        }
        pList->pEntries[i] = nEntry | nBits;
    }
}
