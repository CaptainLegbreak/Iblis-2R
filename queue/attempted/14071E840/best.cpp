#include <xmmintrin.h>

struct Bounds_140710B90
{
    __m128 vMin;                            // 0x00
    __m128 vMax;                            // 0x10
};
struct TreeNode_14071E840
{
    Bounds_140710B90 tBounds;               // 0x00
    char aUnk0x20[0x14];                    // 0x20
    int nHeight;                            // 0x34
    char aUnk0x38[8];                       // 0x38
};
struct sub_000000014071E7E0_Pool
{
    TreeNode_14071E840* pNodes;             // 0x00
    int nCapacity;                          // 0x08
};
void sub_000000014071EFF0(sub_000000014071E7E0_Pool* pPool, int nIndex);   // 0x000000014071EFF0
void sub_000000014071E9B0(sub_000000014071E7E0_Pool* pPool, int nIndex);   // 0x000000014071E9B0
extern const __m128 g_0000000141577E30;   // 0x0000000141577E30

inline float GetX(__m128 v) { return _mm_cvtss_f32(v); }
inline float GetY(__m128 v) { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1))); }
inline float GetZ(__m128 v) { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2))); }
inline __m128 Splat(float f) { return _mm_set_ps1(f); }
inline bool IsFinite(__m128 v)
{
    return (_mm_movemask_ps(_mm_cmpeq_ps(_mm_and_ps(v, g_0000000141577E30), g_0000000141577E30)) & 7) == 0;
}
inline bool IsLessOrEqual(__m128 a, __m128 b) { return (_mm_movemask_ps(_mm_cmple_ps(a, b)) & 7) == 7; }
inline bool IsValid(const Bounds_140710B90& t)
{
    const __m128 v = _mm_sub_ps(t.vMax, t.vMin);
    if (GetX(v) < 0.0f || GetY(v) < 0.0f || GetZ(v) < 0.0f)
        return false;
    return IsFinite(t.vMin) && IsFinite(t.vMax);
}
inline bool Contains(const Bounds_140710B90& a, const Bounds_140710B90& b)
{
    return IsLessOrEqual(a.vMin, b.vMin) && IsLessOrEqual(b.vMax, a.vMax);
}
inline __m128 Sub(const __m128& a, const __m128& b) { return _mm_sub_ps(a, b); }
inline __m128 Add(const __m128& a, const __m128& b) { return _mm_add_ps(a, b); }
inline bool IsLeaf(const TreeNode_14071E840* p) { return p->nHeight == 0; }
inline Bounds_140710B90 Extend(const Bounds_140710B90& t, float fMargin)
{
    const __m128 a = t.vMin;
    const __m128 b = t.vMax;
    const __m128 v = Splat(fMargin);
    Bounds_140710B90 r = { _mm_sub_ps(a, v), _mm_add_ps(b, v) };
    return r;
}

// Moves a leaf of the tree to a new box unless the box it has still fits well.
// 0x000000014071E840
bool sub_000000014071E840(sub_000000014071E7E0_Pool* pTree, int nIndex, const Bounds_140710B90* pBounds, float fMargin)
{
    if (!IsValid(*pBounds))
        return false;
    if (nIndex < 0 || pTree->nCapacity <= nIndex)
        return false;
    const TreeNode_14071E840* const pOld = pTree->pNodes + nIndex;
    if (pOld->nHeight != 0)
        return false;
    const Bounds_140710B90& tOld = pOld->tBounds;
    if (Contains(tOld, *pBounds))
    {
        const Bounds_140710B90 tLarge = Extend(*pBounds, 4.0f * fMargin);
        if (Contains(tLarge, tOld))
            return false;
    }
    sub_000000014071EFF0(pTree, nIndex);
    const Bounds_140710B90 tNew = Extend(*pBounds, fMargin);
    Bounds_140710B90& tTo = pTree->pNodes[nIndex].tBounds;
    tTo.vMin = tNew.vMin;
    tTo.vMax = tNew.vMax;
    sub_000000014071E9B0(pTree, nIndex);
    return true;
}
