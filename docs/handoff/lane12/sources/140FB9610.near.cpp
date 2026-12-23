// Value-noise gradients for a stream of lattice cells: looks up the eight corner values through the permutation
// table, builds the trilinear coefficients, and writes the derivative of the smoothstep-blended noise per cell.
#include <xmmintrin.h>

struct Cell_140FB9610
{
    float aFraction[4];                     // 0x00
    int nX;                                 // 0x10
    unsigned int nY;                        // 0x14
    unsigned int nZ;                        // 0x18
    unsigned int n1C;                       // 0x1C
};
struct Cells_140FB9610
{
    const Cell_140FB9610* pData;            // 0x00
    unsigned int nCount;                    // 0x08
};
struct Gradients_140FB9610
{
    __m128* pData;                          // 0x00
    unsigned int nCount;                    // 0x08
};
extern const unsigned int g_00000001416D0630[];   // 0x00000001416D0630

// Four floats in one register, with the operators the source spells the maths with.
struct Float4_140FB9610
{
    __m128 v;

    Float4_140FB9610() {}
    Float4_140FB9610(__m128 tValue) : v(tValue) {}
    explicit Float4_140FB9610(float f) : v(_mm_set1_ps(f)) {}
    template<int A, int B, int C, int D> Float4_140FB9610 Swizzle() const { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(D, C, B, A)); }
    template<int I> Float4_140FB9610 Splat() const { return Swizzle<I, I, I, I>(); }
};
typedef Float4_140FB9610 F4;
inline F4 operator+(const F4& a, const F4& b) { return _mm_add_ps(a.v, b.v); }
inline F4 operator-(const F4& a, const F4& b) { return _mm_sub_ps(a.v, b.v); }
inline F4 operator*(const F4& a, const F4& b) { return _mm_mul_ps(a.v, b.v); }
inline F4 AddX(const F4& a, const F4& b) { return _mm_add_ss(a.v, b.v); }
inline F4 SubX(const F4& a, const F4& b) { return _mm_sub_ss(a.v, b.v); }
inline F4 Pack(const F4& a, const F4& b, const F4& c) { return _mm_unpacklo_ps(_mm_unpacklo_ps(a.v, b.v), c.v); }

// 0x0000000140FB9610
void sub_0000000140FB9610(void* pThis, const float* pValues, const Cells_140FB9610& tCells, const Gradients_140FB9610& tOut)
{
    const Cell_140FB9610* pCell = tCells.pData;
    const Cell_140FB9610* const pEnd = pCell + tCells.nCount;
    float* pOut = (float*)tOut.pData;
    while (pCell < pEnd)
    {
        const F4 t = _mm_loadu_ps(pCell->aFraction);
        const int nX = pCell->nX;
        const unsigned int nY = pCell->nY;
        const unsigned int nZ = pCell->nZ;
        ++pCell;
        const F4 vBlend = (F4(3.0f) - (t + t)) * (t * t);
        const F4 t6 = t * F4(6.0f);
        const F4 vSlope = t6 - t * t6;

        const unsigned int nA = g_00000001416D0630[nX] + nY;
        const unsigned int nB = g_00000001416D0630[nX + 1] + nY;
        const F4 v00 = _mm_loadu_ps(pValues + (g_00000001416D0630[nA] + nZ));
        const F4 v01 = _mm_loadu_ps(pValues + (g_00000001416D0630[nA + 1] + nZ));
        const F4 v10 = _mm_loadu_ps(pValues + (g_00000001416D0630[nB] + nZ));
        const F4 v11 = _mm_loadu_ps(pValues + (g_00000001416D0630[nB + 1] + nZ));

        const F4 vX0 = v00.Splat<1>();
        const F4 vYZ = SubX(v01.Splat<1>(), vX0);
        const F4 vXY = SubX(v11, v01);
        const F4 vZX = SubX(v10.Splat<1>(), v10);
        const F4 vLinear = Pack(v10, vX0, v01) - v00.Splat<0>();
        const F4 vPairs = Pack(vXY, vZX, vYZ) - vLinear;
        const F4 vAll = AddX(SubX(v00, v11.Splat<1>()), AddX(AddX(vXY, vYZ), vZX));

        const F4 vYzx = vBlend.Swizzle<1, 2, 0, 3>();
        const F4 vZxy = vBlend.Swizzle<2, 0, 1, 3>();
        const F4 vTriple = vAll.Splat<0>() * vZxy * vYzx;
        const F4 vSum = (vPairs.Swizzle<2, 0, 1, 3>() * vZxy - vTriple) + (vYzx * vPairs + vLinear);
        _mm_storeu_ps(pOut, (vSum * vSlope).v);
        pOut += 4;
    }
}
