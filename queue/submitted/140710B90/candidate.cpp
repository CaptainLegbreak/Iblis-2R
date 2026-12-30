#include <emmintrin.h>

struct Bounds_140710B90
{
    __m128 vMin;                            // 0x00
    __m128 vMax;                            // 0x10
};
// A node of the tree: its box, then where its children or its triangles are.
struct TreeNode_140710B90
{
    float aMin[3];                          // 0x00
    float aMax[3];                          // 0x0C
    int nChild;                             // 0x18
    unsigned short nMask;                   // 0x1C
    unsigned char nAxis;                    // 0x1E
    unsigned char nTriangles;               // 0x1F

    const TreeNode_140710B90* GetLeft() const { return this + 1; }
    const TreeNode_140710B90* GetRight() const { return this + nChild; }
};
struct Triangle_140710B90
{
    int aVertices[3];                       // 0x00
    char aUnk0x0C[0x10];                    // 0x0C
    unsigned short nMask;                   // 0x1C
    unsigned char aUnk0x1E[2];              // 0x1E
};
struct InlineIntArray_1407116A0;
struct TreeMesh_140710B90
{
    char aUnk0x00[0x10];                    // 0x00
    __m128 vScale;                          // 0x10
    const TreeNode_140710B90* pNodes;       // 0x20
    const __m128* pVertices;                // 0x28
    const Triangle_140710B90* pTriangles;   // 0x30
    char aUnk0x38[0x0C];                    // 0x38
    int nHeight;                            // 0x44
};
struct InlineIntArray_1407116A0;
void sub_00000001407116A0(InlineIntArray_1407116A0* pArray, const int* pValue);   // 0x00000001407116A0
// The box and triangle test, matched on its own; its body is here so that the compiler sees what the original's link saw.
extern const __m128 g_0000000141577E40;   // 0x0000000141577E40
extern const __m128 g_0000000141577EA0;   // 0x0000000141577EA0
extern const __m128 g_00000001415781D0;   // 0x00000001415781D0
extern const __m128 g_00000001415781E0;   // 0x00000001415781E0
extern const __m128 g_00000001415781F0;   // 0x00000001415781F0

__forceinline __m128 Negate(__m128 v) { return _mm_xor_ps(_mm_set1_ps(-0.0f), v); }
__forceinline __m128 Abs(__m128 v)
{
    const __m128i vZero = _mm_setzero_si128();
    const __m128i vMask = _mm_srli_epi32(_mm_cmpeq_epi32(vZero, vZero), 1);
    return _mm_and_ps(_mm_castsi128_ps(vMask), v);
}
__forceinline __m128 Max3(__m128 a, __m128 b, __m128 c) { return _mm_max_ps(_mm_max_ps(a, b), c); }
__forceinline __m128 Min3(__m128 a, __m128 b, __m128 c) { return _mm_min_ps(_mm_min_ps(a, b), c); }
__forceinline __m128 Cross(__m128 a, __m128 b)
{
    const __m128 a1 = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 b1 = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
    const __m128 c = _mm_sub_ps(_mm_mul_ps(a, b1), _mm_mul_ps(a1, b));
    return _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 0, 2, 1));
}
__forceinline __m128 DotScalar(__m128 a, __m128 b)
{
    __m128 v = _mm_mul_ps(a, b);
    __m128 t = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 1, 2, 1));
    v = _mm_add_ss(v, t);
    t = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    return _mm_add_ss(v, t);
}
__forceinline __m128 Dot(__m128 a, __m128 b)
{
    const __m128 v = DotScalar(a, b);
    return _mm_shuffle_ps(v, v, 0);
}
__forceinline __m128 Normalize(__m128 v)
{
    const __m128 vLength = _mm_sqrt_ss(DotScalar(v, v));
    const __m128 vInverse = _mm_div_ss(_mm_set_ss(1.0f), vLength);
    return _mm_mul_ps(_mm_shuffle_ps(vInverse, vInverse, 0), v);
}
// How far a box reaches along the three crosses of an edge with its axes.
__forceinline __m128 CrossAbs(__m128 a, __m128 b)
{
    __m128 v1 = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 v2 = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 1, 0, 2));
    const __m128 v3 = _mm_mul_ps(v1, v2);
    v1 = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 1, 0, 2));
    v2 = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
    return _mm_add_ps(v3, _mm_mul_ps(v1, v2));
}
__forceinline bool AnyGreater(__m128 a, __m128 b) { return (_mm_movemask_ps(_mm_cmplt_ps(b, a)) & 7) != 0; }
__forceinline bool IsPositive(__m128 v) { return _mm_movemask_ps(_mm_cmplt_ps(g_0000000141577EA0, v)) == 15; }
__forceinline bool Separates(__m128 vEdge, __m128 vSum, __m128 vOther, __m128 vExtent)
{
    const __m128 vAxis = Normalize(vEdge);
    const __m128 vMiddle = _mm_mul_ps(g_00000001415781D0, Abs(Cross(vAxis, vSum)));
    const __m128 vHalf = _mm_mul_ps(g_00000001415781D0, Abs(Cross(vAxis, vOther)));
    const __m128 vBox = CrossAbs(vExtent, Abs(vAxis));
    return AnyGreater(_mm_sub_ps(_mm_sub_ps(vMiddle, vHalf), vBox), g_00000001415781F0);
}

// Whether a triangle touches a box: looks for an axis that separates the two.
// 0x00000001407117B0
static __declspec(noinline) bool sub_00000001407117B0(const Bounds_140710B90* pBounds, __m128 vA, __m128 vB, __m128 vC)
{
    const __m128 vCenter = _mm_mul_ps(g_0000000141577E40, _mm_add_ps(pBounds->vMin, pBounds->vMax));
    const __m128 vExtent = _mm_mul_ps(g_0000000141577E40, _mm_sub_ps(pBounds->vMax, pBounds->vMin));
    const __m128 a = _mm_sub_ps(vA, vCenter);
    const __m128 b = _mm_sub_ps(vB, vCenter);
    const __m128 c = _mm_sub_ps(vC, vCenter);
    const __m128 vLow = Min3(a, b, c);
    const __m128 vHigh = Max3(a, b, c);
    const __m128 vGap = _mm_max_ps(_mm_sub_ps(vLow, vExtent), _mm_sub_ps(Negate(vExtent), vHigh));
    if (AnyGreater(vGap, g_00000001415781E0))
        return false;
    const __m128 e1 = _mm_sub_ps(vB, vA);
    const __m128 e2 = _mm_sub_ps(vC, vB);
    const __m128 e3 = _mm_sub_ps(vA, vC);
    const __m128 vNormal = Cross(e1, e2);
    const __m128 vReach = Dot(Abs(vNormal), vExtent);
    const __m128 vDistance = Abs(Dot(vNormal, a));
    if (IsPositive(_mm_sub_ps(vDistance, vReach)))
        return false;
    if (Separates(e1, _mm_add_ps(a, c), e3, vExtent))
        return false;
    if (Separates(e2, _mm_add_ps(b, a), e1, vExtent))
        return false;
    if (Separates(e3, _mm_add_ps(c, b), e2, vExtent))
        return false;
    return true;
}

inline __m128 LoadVector(const float* p) { return _mm_loadu_ps(p); }
inline bool Overlap(const __m128& vMin, const __m128& vMax, const TreeNode_140710B90* p)
{
    const __m128 vNodeMin = *reinterpret_cast<const __m128*>(p->aMin);
    const __m128 vNodeMax = LoadVector(p->aMax);
    const __m128 a = _mm_sub_ps(vNodeMax, vMin);
    const __m128 b = _mm_sub_ps(vMax, vNodeMin);
    return !(_mm_movemask_ps(_mm_or_ps(a, b)) & 7);
}
inline void Add(InlineIntArray_1407116A0* p, int n) { sub_00000001407116A0(p, &n); }
// Collects the triangles of a mesh that touch a box and share a bit with the mask.
// 0x0000000140710B90
void sub_0000000140710B90(const TreeMesh_140710B90* pMesh, InlineIntArray_1407116A0* pTriangles, const Bounds_140710B90* pBounds, unsigned short nMask)
{
    if (!pMesh->pNodes)
        return;
    Bounds_140710B90 tBounds;
    const __m128 vMin = _mm_mul_ps(pMesh->vScale, pBounds->vMin);
    const __m128 vMax = _mm_mul_ps(pMesh->vScale, pBounds->vMax);
    tBounds.vMin = vMin;
    tBounds.vMax = vMax;
    if (pMesh->nHeight >= 128)
        return;
    const TreeNode_140710B90* apStack[128];
    int nStack = 0;
    apStack[nStack++] = pMesh->pNodes;
    while (nStack)
    {
        const TreeNode_140710B90* const pNode = apStack[--nStack];
        if (!(pNode->nMask & nMask))
            continue;
        if (!Overlap(vMin, vMax, pNode))
            continue;
        if (!pNode->nTriangles)
        {
            apStack[nStack++] = pNode->GetRight();
            apStack[nStack++] = pNode->GetLeft();
        }
        else
        {
            const int nFirst = pNode->nChild;
            const int nCount = pNode->nTriangles;
            for (int i = 0; i < nCount; ++i)
            {
                const int nTriangle = nFirst + i;
                const Triangle_140710B90* const pTriangle = pMesh->pTriangles + nFirst + i;
                if (!(pTriangle->nMask & nMask))
                    continue;
                if (sub_00000001407117B0(&tBounds, pMesh->pVertices[pTriangle->aVertices[0]], pMesh->pVertices[pTriangle->aVertices[1]], pMesh->pVertices[pTriangle->aVertices[2]]))
                    Add(pTriangles, nTriangle);
            }
        }
    }
}
