// Welds near-duplicate points in an array of 0x50-byte entries: measures the bounding box of the positions, builds a
// per-axis tolerance from a relative part (times the box size) and an absolute part, marks every later entry whose
// x, y and z all lie within the tolerance of an earlier kept entry, then packs the kept entries to the front.
// Nothing happens when both tolerances are zero or negative on every lane.

#include <xmmintrin.h>
#include <emmintrin.h>

extern const __m128 g_000000014165A3B0;    // 0x000000014165A3B0  FLT_MAX on every lane
extern const __m128 g_0000000141825860;    // 0x0000000141825860  -0.0 on every lane (sign bits)
extern const __m128 g_000000014165A140;    // 0x000000014165A140  zero
extern const __m128i g_00000001418261A0;   // 0x00000001418261A0  all bits set

struct WeldPoint_1407987C0
{
    __m128 aData[3];                        // 0x00
    __m128 vPosition;                       // 0x30
    __m128 vExtra;                          // 0x40  byte 8 of it is the removed flag
};

struct WeldArray_1407987C0
{
    void* pUnk00;                           // 0x00
    WeldPoint_1407987C0* pData;             // 0x08
    int nCount;                             // 0x10
};

inline bool& IsRemoved(WeldPoint_1407987C0& tPoint)
{
    return *reinterpret_cast<bool*>(reinterpret_cast<char*>(&tPoint) + 0x48);
}

// 0x00000001407987C0
void sub_00000001407987C0(WeldArray_1407987C0* pArray, __m128 vRelative, __m128 vAbsolute)
{
    int nCount = pArray->nCount;
    if (!nCount)
        return;

    __m128 vMin = g_000000014165A3B0;
    __m128 vMax = _mm_xor_ps(g_0000000141825860, g_000000014165A3B0);
    if (nCount > 0)
    {
        WeldPoint_1407987C0* pPoint = pArray->pData;
        for (unsigned long long n = nCount; n; --n, ++pPoint)
        {
            vMin = _mm_min_ps(vMin, pPoint->vPosition);
            vMax = _mm_max_ps(vMax, pPoint->vPosition);
        }
    }
    __m128 vExtent = _mm_sub_ps(vMax, vMin);
    if (_mm_movemask_ps(_mm_cmple_ps(vRelative, g_000000014165A140)) == 0xF &&
        _mm_movemask_ps(_mm_cmple_ps(vAbsolute, g_000000014165A140)) == 0xF)
        return;

    __m128 vTolerance = _mm_max_ps(_mm_mul_ps(vRelative, vExtent), vAbsolute);

    for (int i = 0; i < nCount; ++i)
    {
        if (IsRemoved(pArray->pData[i]))
            continue;
        __m128 vPosition = pArray->pData[i].vPosition;
        for (int j = i + 1; j < pArray->nCount; ++j)
        {
            WeldPoint_1407987C0& tOther = pArray->pData[j];
            if (IsRemoved(tOther))
                continue;
            __m128 vDelta = _mm_and_ps(_mm_sub_ps(tOther.vPosition, vPosition), _mm_castsi128_ps(_mm_srli_epi32(g_00000001418261A0, 1)));
            if ((_mm_movemask_ps(_mm_cmplt_ps(vDelta, vTolerance)) & 7) == 7)
                IsRemoved(tOther) = true;
        }
        nCount = pArray->nCount;
    }

    int nKept = 0;
    for (int i = 0; i < pArray->nCount; ++i)
    {
        if (IsRemoved(pArray->pData[i]))
            continue;
        pArray->pData[nKept] = pArray->pData[i];
        ++nKept;
    }
    pArray->nCount = nKept;
}
