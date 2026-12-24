struct Vector2_1410496A0
{
    float x;
    float y;

    float& operator[](int i) { return (&x)[i]; }
    const float& operator[](int i) const { return (&x)[i]; }
};
inline Vector2_1410496A0 operator+(const Vector2_1410496A0& a, const Vector2_1410496A0& b) { Vector2_1410496A0 r; for (int i = 0; i < 2; ++i) r[i] = a[i] + b[i]; return r; } 
inline Vector2_1410496A0 operator-(const Vector2_1410496A0& a, const Vector2_1410496A0& b) { Vector2_1410496A0 r; r.x = a.x - b.x; r.y = a.y - b.y; return r; } 
inline Vector2_1410496A0 operator*(const Vector2_1410496A0& a, float f) { Vector2_1410496A0 r; for (int i = 0; i < 2; ++i) r[i] = a[i] * f; return r; } 


struct Vector4_14104B030
{
    float a[4];
    Vector4_14104B030();   // 0x00000001402DCFB0
    Vector4_14104B030(float fX, float fY, float fZ, float fW) { a[0] = fX; a[1] = fY; a[2] = fZ; a[3] = fW; }
};

// An axis-aligned box: its centre twice (x, y, x, y) and its half extents twice.
struct Box_1410496A0
{
    float vCenter[4];
    float vExtents[4];
};

bool sub_00000001410496A0(const Vector2_1410496A0* pA, const Vector2_1410496A0* pB, const Vector2_1410496A0* pC, const Box_1410496A0* pBox);   // 0x00000001410496A0

struct Rect_14104B030
{
    Vector2_1410496A0 vMin;
    Vector2_1410496A0 vMax;

    Vector2_1410496A0 Center() const { return (vMin + vMax) * 0.5f; }
    Vector2_1410496A0 Extents() const { return (vMax - vMin) * 0.5f; }
};

// Triangle entries: the low 24 bits are the first index, the top four bits the tiles that show the triangle.
struct Triangles_14104B030
{
    unsigned int* pData;            // 0x00
    unsigned int nCount;            // 0x08
};

struct Vertices_14104B030
{
    const Vector2_1410496A0* pData; // 0x00
};

// Tests each triangle against four tiles, marks the tiles it touches in bits 24 to 27 of its entry, and counts the triangles per tile.
// 0x000000014104B030
void sub_000000014104B030(const Rect_14104B030* pTiles, const unsigned short* pIndices, Triangles_14104B030* pTriangles, const Vertices_14104B030* pVertices, unsigned int nListMask, unsigned int* pCounts)
{
    Vector4_14104B030 aBoxes[4][2];
    for (int i = 0; i < 4; ++i)
    {
        const Rect_14104B030& r = pTiles[i];
        const Vector2_1410496A0 vC = (r.vMin + r.vMax) * 0.5f; const Vector2_1410496A0 vE = (r.vMax - r.vMin) * 0.5f;
        aBoxes[i][0] = Vector4_14104B030(vC.x, vC.y, vC.x, vC.y);
        aBoxes[i][1] = Vector4_14104B030(vE.x, vE.y, vE.x, vE.y);
    }
    for (unsigned int t = 0; t < pTriangles->nCount; ++t)
    {
        unsigned int nFirst = pTriangles->pData[t] & 0xF0FFFFFF;
        unsigned int nIndex = nFirst + ((nFirst * 2) & nListMask);
        const Vector2_1410496A0* pA = &pVertices->pData[pIndices[nIndex]];
        const Vector2_1410496A0* pB = &pVertices->pData[pIndices[nIndex + 1]];
        const Vector2_1410496A0* pC = &pVertices->pData[pIndices[nIndex + 2]];
        unsigned int nMask = 0;
        for (unsigned int i = 0; i < 4; ++i)
        {
            unsigned int nHit = sub_00000001410496A0(pA, pB, pC, (const Box_1410496A0*)aBoxes[i]);
            pCounts[i] += nHit;
            nMask |= nHit << (i + 24);
        }
        pTriangles->pData[t] = nFirst | nMask;
    }
}
