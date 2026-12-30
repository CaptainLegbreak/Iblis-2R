#include <emmintrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

typedef void (*FreeHook_1406FD790)(void* pMemory);
extern FreeHook_1406FD790 g_0000000141E09438;   // 0x0000000141E09438
static inline void FreeMemory(void* pMemory)
{
    if (g_0000000141E09438)
        g_0000000141E09438(pMemory);
    else
        sub_0000000140B3AC60()->Free(pMemory);
}


// A growable array of ints that starts on its own 256-entry buffer.
struct IntArray_1406FE5A0
{
    int* pData;                             // 0x000
    int aInline[256];                       // 0x008
    int nSize;                              // 0x408
    int nCapacity;                          // 0x40C

    IntArray_1406FE5A0() : pData(aInline), nSize(0), nCapacity(256)
    {
        for (int nOnce = 1; nOnce; --nOnce) {}   // non-original: turns the register choice to the original's
    }
    ~IntArray_1406FE5A0()
    {
        if (pData != aInline)
            FreeMemory(pData);
    }
    void PushBack(const int& nValue);       // 0x00000001406FE5A0
    int GetCount() const { return nSize; }
    int Pop()
    {
        --nSize;
        return pData[nSize];
    }
};

struct Transform_1406F1550
{
    __m128 vX;                              // 0x00
    __m128 vY;                              // 0x10
    __m128 vZ;                              // 0x20
    __m128 vPosition;                       // 0x30
};
static const __m128 g_0000000141577E20 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141577E20
static const __m128 g_0000000141736590 = { 1.0f, 1.0f, 1.0f, 0.0f };   // 0x0000000141736590
static const __m128 g_0000000141577DE0 = _mm_castsi128_ps(_mm_setr_epi32(-1, -1, -1, 0));   // 0x0000000141577DE0
static const __m128 g_00000001415781D0 = { 0.5f, 0.5f, 0.5f, 0.5f };   // 0x00000001415781D0
static const __m128 g_0000000141577E40 = { 0.5f, 0.5f, 0.5f, 0.5f };   // 0x0000000141577E40
static const __m128 g_0000000141577FA0 = _mm_castsi128_ps(_mm_set1_epi32(0x34000000));   // 0x0000000141577FA0
static const __m128 g_0000000141577FB0 = _mm_castsi128_ps(_mm_set1_epi32(0x3C866219));   // 0x0000000141577FB0

inline void Add(__m128& p, const __m128& v) { p = _mm_add_ps(p, v); }
inline __m128 Min(__m128 a, __m128 b) { return _mm_min_ps(a, b); }
inline __m128 Max(__m128 a, __m128 b) { return _mm_max_ps(a, b); }
inline __m128 Cross(__m128 a, __m128 b)
{
    __m128 a1 = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 b1 = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
    a1 = _mm_mul_ps(a1, b);
    b1 = _mm_mul_ps(a, b1);
    __m128 c = _mm_sub_ps(b1, a1);
    return _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 0, 2, 1));
}
inline __m128 Abs(__m128 v)
{
    const __m128i vZero = _mm_setzero_si128();
    return _mm_and_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_cmpeq_epi32(vZero, vZero), 1)), v);
}
inline __m128 Rotate(Transform_1406F1550 t, __m128 v)
{
    const __m128 y = _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 x = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 z = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2));
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(y, t.vY), _mm_mul_ps(x, t.vX)), _mm_mul_ps(z, t.vZ));
}
inline Transform_1406F1550 MakeTransform(__m128 vRotation, __m128 vPosition)
{
    const __m128 vTwice = _mm_add_ps(vRotation, vRotation);
    const __m128 vSquares = _mm_mul_ps(vRotation, vTwice);
    __m128 a = _mm_shuffle_ps(vSquares, vSquares, _MM_SHUFFLE(3, 0, 0, 1));
    a = _mm_and_ps(a, g_0000000141577DE0);
    __m128 b = _mm_shuffle_ps(vSquares, vSquares, _MM_SHUFFLE(3, 1, 2, 2));
    b = _mm_and_ps(b, g_0000000141577DE0);
    __m128 r0 = _mm_sub_ps(g_0000000141736590, a);
    r0 = _mm_sub_ps(r0, b);
    a = _mm_shuffle_ps(vRotation, vRotation, _MM_SHUFFLE(3, 1, 0, 0));
    b = _mm_shuffle_ps(vTwice, vTwice, _MM_SHUFFLE(3, 2, 1, 2));
    a = _mm_mul_ps(a, b);
    b = _mm_shuffle_ps(vRotation, vRotation, _MM_SHUFFLE(3, 3, 3, 3));
    __m128 c = _mm_shuffle_ps(vTwice, vTwice, _MM_SHUFFLE(3, 0, 2, 1));
    b = _mm_mul_ps(b, c);
    const __m128 r1 = _mm_add_ps(a, b);
    const __m128 r2 = _mm_sub_ps(a, b);
    a = _mm_shuffle_ps(r1, r2, _MM_SHUFFLE(1, 0, 2, 1));
    a = _mm_shuffle_ps(a, a, _MM_SHUFFLE(1, 3, 2, 0));
    b = _mm_shuffle_ps(r1, r2, _MM_SHUFFLE(2, 2, 0, 0));
    b = _mm_shuffle_ps(b, b, _MM_SHUFFLE(2, 0, 2, 0));
    Transform_1406F1550 t;
    const __m128 x = _mm_shuffle_ps(r0, a, _MM_SHUFFLE(1, 0, 3, 0));
    t.vX = _mm_shuffle_ps(x, x, _MM_SHUFFLE(1, 3, 2, 0));
    const __m128 y = _mm_shuffle_ps(r0, a, _MM_SHUFFLE(3, 2, 3, 1));
    t.vY = _mm_shuffle_ps(y, y, _MM_SHUFFLE(1, 3, 0, 2));
    t.vZ = _mm_shuffle_ps(b, r0, _MM_SHUFFLE(3, 2, 1, 0));
    t.vPosition = vPosition;
    return t;
}

struct Bounds_1406FE180
{
    __m128 vMin;                            // 0x00
    __m128 vMax;                            // 0x10

    __m128 GetCenter() const { return _mm_mul_ps(g_0000000141577E40, _mm_add_ps(vMax, vMin)); }
    __m128 GetExtent() const { return _mm_mul_ps(g_0000000141577E40, _mm_sub_ps(vMax, vMin)); }
};
inline bool Overlaps(const Bounds_1406FE180& a, const Bounds_1406FE180& b)
{
    return !(_mm_movemask_ps(_mm_or_ps(_mm_sub_ps(a.vMax, b.vMin), _mm_sub_ps(b.vMax, a.vMin))) & 7);
}
// A shape swept from one place to another: a ball, or the points of a hull with a radius around them.
struct CastInput_1406FE180
{
    __m128 vOrigin;                         // 0x00
    __m128 vTarget;                         // 0x10
    __m128 vMaxFraction;                    // 0x20
    const __m128* pPoints;                  // 0x30
    int nPoints;                            // 0x38
    __m128 vRotation;                       // 0x40
    __m128 vRadius;                         // 0x50
    __m128 aUnk0x60[2];                     // 0x60

    // The ray that the middle of the shape's bounds follows, and how far the bounds reach from there.
    __m128 GetRay(__m128* pOrigin, __m128* pTarget) const
    {
        __m128 vFrom = vOrigin;
        __m128 vTo = vTarget;
        __m128 vExtent = vRadius;
        if (nPoints > 0)
        {
            const Transform_1406F1550 t = MakeTransform(vRotation, g_0000000141577E20);
            __m128 v = Rotate(t, pPoints[0]);
            __m128 vMin = v;
            __m128 vMax = v;
            for (int i = 1; i < nPoints; ++i)
            {
                v = Rotate(t, pPoints[i]);
                vMin = Min(vMin, v);
                vMax = Max(vMax, v);
            }
            const __m128 vCenter = _mm_mul_ps(g_00000001415781D0, _mm_add_ps(vMin, vMax));
            Add(vFrom, vCenter);
            Add(vTo, vCenter);
            vExtent = _mm_mul_ps(g_00000001415781D0, _mm_sub_ps(vMax, vMin));
            Add(vExtent, vRadius);
        }
        *pOrigin = vFrom;
        *pTarget = vTo;
        return vExtent;
    }
};
struct Node_1406FE180
{
    Bounds_1406FE180 tBounds;               // 0x00
    void* pUserData;                        // 0x20
    int nParent;                            // 0x28
    int nChildA;                            // 0x2C
    int nChildB;                            // 0x30
    int nHeight;                            // 0x34
    char aUnk0x38[8];                       // 0x38

    bool IsLeaf() const { return nChildA == -1; }
};
struct Tree_1406FE180
{
    Node_1406FE180* pNodes;                 // 0x00
    char aUnk0x08[0xC];                     // 0x08
    int nRoot;                              // 0x14
};
struct CastContext_1406FC340;
int sub_00000001406FC340(CastContext_1406FC340* pContext, __m128* pFraction, const CastInput_1406FE180* pInput, int nShape);   // 0x00000001406FC340
struct Callback_1406FE180
{
    __m128 vFraction;                       // 0x00
    CastContext_1406FC340* pContext;        // 0x10

    int operator()(__m128* pFraction, const CastInput_1406FE180* pInput, const Tree_1406FE180*, int, void* pUserData)
    {
        const int nResult = sub_00000001406FC340(pContext, pFraction, pInput, (int)reinterpret_cast<long long>(pUserData));
        if (nResult == 2)
            vFraction = Min(vFraction, *pFraction);
        return nResult;
    }
};
inline __m128 CrossAbs(__m128 a, __m128 b)
{
    __m128 u = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 v = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 1, 0, 2));
    const __m128 r = _mm_mul_ps(u, v);
    u = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 1, 0, 2));
    v = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
    return _mm_add_ps(r, _mm_mul_ps(u, v));
}
inline bool IsAnyGreater(__m128 a, __m128 b) { return (_mm_movemask_ps(_mm_cmplt_ps(b, a)) & 7) != 0; }
inline bool IsLess(__m128 a, __m128 b) { return _mm_movemask_ps(_mm_cmplt_ps(a, b)) == 15; }

// Hands every leaf whose bounds the swept shape may touch to the callback, which can shorten the sweep or end it.
// 0x00000001406FE180
void sub_00000001406FE180(const Tree_1406FE180* pTree, Callback_1406FE180* pCallback, const CastInput_1406FE180* pInput)
{
    CastInput_1406FE180 tInput = *pInput;
    __m128 vOrigin = tInput.vOrigin;
    __m128 vTarget = tInput.vTarget;
    const __m128 vExtent = tInput.GetRay(&vOrigin, &vTarget);
    const __m128 vMove = _mm_sub_ps(vTarget, vOrigin);
    const __m128 vReach = _mm_add_ps(Abs(vMove), g_0000000141577FA0);
    __m128 vEnd = _mm_add_ps(vOrigin, _mm_mul_ps(tInput.vMaxFraction, vMove));
    Bounds_1406FE180 tPath;
    tPath.vMin = Min(vOrigin, vEnd);
    tPath.vMax = Max(vOrigin, vEnd);
    if (pTree->nRoot == -1)
        return;
    IntArray_1406FE5A0 tStack;
    tStack.PushBack(pTree->nRoot);
    while (tStack.GetCount() > 0)
    {
        const int nNode = tStack.Pop();
        const Node_1406FE180* const pNode = &pTree->pNodes[nNode];
        Bounds_1406FE180 tBounds;
        tBounds.vMin = _mm_sub_ps(pNode->tBounds.vMin, vExtent);
        tBounds.vMax = _mm_add_ps(pNode->tBounds.vMax, vExtent);
        if (!Overlaps(tBounds, tPath))
            continue;
        const __m128 vCenter = tBounds.GetCenter();
        const __m128 vHalf = tBounds.GetExtent();
        const __m128 vOut = _mm_sub_ps(vOrigin, vCenter);
        const __m128 vLimit = CrossAbs(vHalf, vReach);
        const __m128 vGap = _mm_sub_ps(Abs(Cross(vOut, vMove)), vLimit);
        if (IsAnyGreater(vGap, g_0000000141577FB0))
            continue;
        if (!pNode->IsLeaf())
        {
            tStack.PushBack(pNode->nChildA);
            tStack.PushBack(pNode->nChildB);
        }
        else
        {
            __m128 vFraction;
            const int nResult = (*pCallback)(&vFraction, &tInput, pTree, nNode, pNode->pUserData);
            if (nResult == 1)
                return;
            if (nResult == 2 && IsLess(vFraction, tInput.vMaxFraction))
            {
                tInput.vMaxFraction = vFraction;
                vEnd = _mm_add_ps(vOrigin, _mm_mul_ps(tInput.vMaxFraction, vMove));
                tPath.vMin = Min(vOrigin, vEnd);
                tPath.vMax = Max(vOrigin, vEnd);
            }
        }
    }
}
