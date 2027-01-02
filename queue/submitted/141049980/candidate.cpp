// Areas of the chosen triangles of a flat mesh: half the cross product of two sides, without its sign. The indices are
// 2 or 4 bytes wide; in a list of triangles each one has three of its own, otherwise it starts one further than the last.
extern "C" double fabs(double);
#pragma intrinsic(fabs)

// The caller goes by the registers that this leaves alone.
// 0x00000001400AFBD0
static __declspec(noinline) float sub_00000001400AFBD0(float f)
{
    return (float)fabs(f);
}

struct Vec2_141049980 { float x, y; };
template <class T> struct Array_141049980 { T* p; unsigned int n; };
struct Indices_141049980
{
    char gap0[0x20];
    int nKind;                 // 0x20  1 is a list of triangles
    int nIndexSize;            // 0x24
    char gap28[8];
    const void* pIndices;      // 0x30
};

__forceinline float Area_141049980(const Vec2_141049980& a, const Vec2_141049980& b, const Vec2_141049980& c)
{
    return ((b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x)) * 0.5f;
}

__forceinline const unsigned int& Select_141049980(bool bFirst, const unsigned int& a, const unsigned int& b)
{
    return bFirst ? a : b;
}

template <class T> __forceinline void Areas_141049980(const Array_141049980<unsigned int>& tList, const Array_141049980<float>& tOut,
    const T* pIndices, int nKind, const Array_141049980<Vec2_141049980>& tPoints)
{
    for (unsigned int i = 0; i < tList.n; ++i)
    {
        const unsigned int nTriangle = tList.p[i];
        const unsigned int nTriple = nTriangle * 3;
        const unsigned int nFirst = Select_141049980(nKind == 1, nTriple, nTriangle);
        unsigned int aCorner[3];
        for (int k = 0; k < 3; ++k)
            aCorner[k] = pIndices[nFirst + k];
        const Vec2_141049980& a = tPoints.p[aCorner[0]];
        const Vec2_141049980& b = tPoints.p[aCorner[1]];
        const Vec2_141049980& c = tPoints.p[aCorner[2]];
        tOut.p[i] = sub_00000001400AFBD0(Area_141049980(a, b, c));
    }
}

// 0x0000000141049980
void sub_0000000141049980(const Array_141049980<unsigned int>& tList, const Array_141049980<float>& tOut, const Indices_141049980& tIndices,
    const Array_141049980<Vec2_141049980>& tPoints)
{
    const int nKind = tIndices.nKind;
    switch (tIndices.nIndexSize)
    {
    case 2:
        Areas_141049980(tList, tOut, static_cast<const unsigned short*>(tIndices.pIndices), nKind, tPoints);
        break;
    case 4:
        Areas_141049980(tList, tOut, static_cast<const unsigned int*>(tIndices.pIndices), nKind, tPoints);
        break;
    }
}
