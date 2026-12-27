#include <xmmintrin.h>

// iblis: differs the box is two vectors here
struct sub_000000014071E7E0_Slot
{
    __m128 vMin;                            // 0x00
    __m128 vMax;                            // 0x10
    void* pObject;
    int nNextFree;
    int nA;
    int nB;
    int nC;
    char pad38[8];
};

struct sub_000000014071E7E0_Pool
{
    sub_000000014071E7E0_Slot* pSlots;
    int nCapacity;
    int nUsed;
    int nFreeHead;
    int nRoot;                              // 0x14
};

struct Box_14071E840
{
    __m128 vMin;                            // 0x00
    __m128 vMax;                            // 0x10
};
void sub_000000014071EFF0(sub_000000014071E7E0_Pool* pPool, int nIndex);   // 0x000000014071EFF0
void sub_000000014071E9B0(sub_000000014071E7E0_Pool* pPool, int nIndex);   // 0x000000014071E9B0
extern const __m128 g_0000000141577E30;   // 0x0000000141577E30
inline float GetY_14071E840(__m128 v) { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1))); }
inline float GetZ_14071E840(__m128 v) { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2))); }
inline bool IsFinite_14071E840(__m128 v)
{
    return (_mm_movemask_ps(_mm_cmpeq_ps(_mm_and_ps(v, g_0000000141577E30), g_0000000141577E30)) & 7) == 0;
}
inline bool LessEqual_14071E840(__m128 a, __m128 b) { return (_mm_movemask_ps(_mm_cmple_ps(a, b)) & 7) == 7; }
inline bool IsValid_14071E840(__m128 vMin, __m128 vMax)
{
    const __m128 vSize = _mm_sub_ps(vMax, vMin);
    if (0.0f > _mm_cvtss_f32(vSize) || 0.0f > GetY_14071E840(vSize) || 0.0f > GetZ_14071E840(vSize))
        return false;
    return IsFinite_14071E840(vMin) && IsFinite_14071E840(vMax);
}

inline bool IsValid2(const Box_14071E840* p) { return IsValid_14071E840(_mm_loadu_ps((const float*)&p->vMin), _mm_loadu_ps((const float*)&p->vMax)); }
inline bool IsValid3(__m128 vMin, __m128 vMax, float fZero)
{
    const __m128 vSize = _mm_sub_ps(vMax, vMin);
    if (fZero > _mm_cvtss_f32(vSize) || fZero > GetY_14071E840(vSize) || fZero > GetZ_14071E840(vSize))
        return false;
    return IsFinite_14071E840(vMin) && IsFinite_14071E840(vMax);
}
inline bool IsValid4(const Box_14071E840& t)
{
    const __m128 vMax = _mm_loadu_ps((const float*)&t.vMax);
    const __m128 vZero = _mm_setzero_ps();
    const __m128 vMin = _mm_loadu_ps((const float*)&t.vMin);
    const __m128 vSize = _mm_sub_ps(vMax, vMin);
    if (_mm_comigt_ss(vZero, vSize) || _mm_comigt_ss(vZero, _mm_shuffle_ps(vSize, vSize, 0x55)) || _mm_comigt_ss(vZero, _mm_shuffle_ps(vSize, vSize, 0xAA)))
        return false;
    return IsFinite_14071E840(vMin) && IsFinite_14071E840(vMax);
}
inline Box_14071E840 Grow(const Box_14071E840& t, float f)
{
    const __m128 v = _mm_set1_ps(f);
    Box_14071E840 r;
    r.vMin = _mm_sub_ps(_mm_loadu_ps((const float*)&t.vMin), v);
    r.vMax = _mm_add_ps(v, _mm_loadu_ps((const float*)&t.vMax));
    return r;
}
inline void Set2(sub_000000014071E7E0_Slot* p, __m128 a, __m128 b) { _mm_storeu_ps((float*)&p->vMin, a); _mm_storeu_ps((float*)&p->vMax, b); }
inline void Set(sub_000000014071E7E0_Slot* p, const Box_14071E840& t) { Set2(p, t.vMin, t.vMax); }
inline Box_14071E840 Grow2(const Box_14071E840& t, float f) { const __m128 v = _mm_set1_ps(f); Box_14071E840 r; r.vMin = _mm_sub_ps(t.vMin, v); r.vMax = _mm_add_ps(t.vMax, v); return r; }
inline Box_14071E840 Grow3(__m128 a, __m128 b, float f) { const __m128 v = _mm_set1_ps(f); a = _mm_sub_ps(a, v); b = _mm_add_ps(b, v); return Box_14071E840{ a, b }; }
inline bool Contains(__m128 a, __m128 b, const Box_14071E840& t) { return LessEqual_14071E840(t.vMin, a) && LessEqual_14071E840(b, t.vMax); }
inline Box_14071E840 Load(const Box_14071E840& t) { Box_14071E840 r; r.vMin = _mm_loadu_ps((const float*)&t.vMin); r.vMax = _mm_loadu_ps((const float*)&t.vMax); return r; }
inline void GrowBy(__m128& a, __m128& b, float f) { const __m128 v = _mm_set1_ps(f); a = _mm_sub_ps(a, v); b = _mm_add_ps(b, v); }
inline bool Within(__m128 a, __m128 b, __m128 c, __m128 d) { return LessEqual_14071E840(c, a) && LessEqual_14071E840(b, d); }
inline bool IsValid6(__m128 vMin, __m128 vMax)
{
    const __m128 vZero = _mm_setzero_ps();
    const __m128 vSize = _mm_sub_ps(vMax, vMin);
    if (_mm_comigt_ss(vZero, vSize) || _mm_comigt_ss(vZero, _mm_shuffle_ps(vSize, vSize, 0x55)) || _mm_comigt_ss(vZero, _mm_shuffle_ps(vSize, vSize, 0xAA)))
        return false;
    return IsFinite_14071E840(vMin) && IsFinite_14071E840(vMax);
}
inline bool IsValid5(const Box_14071E840& t) { return IsValid6(t.vMin, t.vMax); }
// Moves a leaf of the box tree: a box still inside the fat one that is kept, and not much smaller, changes nothing.
// 0x000000014071E840
bool sub_000000014071E840(sub_000000014071E7E0_Pool* pPool, int nIndex, const Box_14071E840* pBox, float fMargin)
{
    const Box_14071E840 tBox = Load(*pBox);
    if (!IsValid5(tBox))
        return false;
    const __m128 vMax = tBox.vMax, vMin = tBox.vMin;
    if (nIndex < 0 || pPool->nCapacity <= nIndex)
        return false;
    sub_000000014071E7E0_Slot* pNode = &pPool->pSlots[nIndex];
    if (pNode->nC != 0)
        return false;
    const __m128 vSlotMin = _mm_loadu_ps((const float*)&pNode->vMin);
    if (LessEqual_14071E840(vSlotMin, vMin))
    {
        const __m128 vSlotMax = _mm_loadu_ps((const float*)&pNode->vMax);
        if (LessEqual_14071E840(vMax, vSlotMax))
        {
            __m128 a = vMin, b = vMax;
            GrowBy(a, b, fMargin * 4.0f);
            if (LessEqual_14071E840(a, vSlotMin) && LessEqual_14071E840(vSlotMax, b))
                return false;
        }
    }
    sub_000000014071EFF0(pPool, nIndex);
    Box_14071E840 t = Load(*pBox);
    GrowBy(t.vMin, t.vMax, fMargin);
    Set(&pPool->pSlots[nIndex], t);
    sub_000000014071E9B0(pPool, nIndex);
    return true;
}
