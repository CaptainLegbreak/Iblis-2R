#include <emmintrin.h>
extern "C" int abs(int);
#pragma intrinsic(abs)
struct sub_0000000140F7F840_Row
{
    int nValue;                             // 0x00
    int nUnused04;                          // 0x04
    int nUnused08;                          // 0x08
};
extern int g_0000000141E75CBC;   // 0x0000000141E75CBC
extern sub_0000000140F7F840_Row g_0000000141C37830[];   // 0x0000000141C37830

struct alignas(16) Vec4_140FCC1C0
{
    float x, y, z, w;

    Vec4_140FCC1C0();   // 0x00000001402DCFB0
};
struct Matrix_140FCC1C0
{
    Vec4_140FCC1C0 r[4];                    // 0x00
};
struct Rows_140FCC1C0
{
    struct Row { float x, y, z, w; } r[4];  // 0x00
};
struct Points_140FDBB60
{
    float* pData;                           // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline bool IsEmpty() const { return !pData || !nCount; }
};
struct Context_140FDBB60
{
    unsigned int nFlags;                    // 0x00
    int nPrimitive;                         // 0x04
    char a08[0x60];
    Points_140FDBB60 tPositions;            // 0x68
    Points_140FDBB60 tNormals;              // 0x78
    void* pRandom;                          // 0x88
};

extern const __m128 g_00000001415E6B80;   // 0x00000001415E6B80
extern const __m128 g_00000001415E6BF0;   // 0x00000001415E6BF0

struct Matrix_140FF8750
{
    float a[4][4];                          // 0x00
};
// Turns an array of vectors by a matrix without its last row: a single one first when their number is odd, then two at a time with a
// prefetch ahead.
// Copied-in: the verified body of 0x140FF8750, so that the compiler knows which registers it leaves alone.
// 0x0000000140FF8750
static __declspec(noinline) void sub_0000000140FF8750(const Matrix_140FF8750* pMatrix, float* pVectors, unsigned int nCount)
{
    const __m128 vRow0 = _mm_load_ps(pMatrix->a[0]);
    const __m128 vRow1 = _mm_load_ps(pMatrix->a[1]);
    const __m128 vRow2 = _mm_load_ps(pMatrix->a[2]);
    if (nCount & 1)
    {
        const __m128 v = _mm_loadu_ps(pVectors);
        const __m128 vResult = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0xAA), vRow2), _mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), vRow0)),
            _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), vRow1));
        _mm_storel_pi((__m64*)pVectors, vResult);
        _mm_store_ss(pVectors + 2, _mm_movehl_ps(vResult, vResult));
        pVectors += 4;
    }
    for (unsigned int nPairs = nCount >> 1; nPairs; --nPairs)
    {
        __m128 a = _mm_load_ss(pVectors);
        __m128 b = _mm_load_ss(pVectors + 4);
        _mm_prefetch((const char*)(pVectors + 12), _MM_HINT_NTA);
        __m128 c = _mm_load_ss(pVectors + 1);
        __m128 d = _mm_load_ss(pVectors + 5);
        a = _mm_shuffle_ps(a, a, 0);
        b = _mm_shuffle_ps(b, b, 0);
        a = _mm_mul_ps(a, vRow0);
        b = _mm_mul_ps(b, vRow0);
        c = _mm_shuffle_ps(c, c, 0);
        d = _mm_shuffle_ps(d, d, 0);
        c = _mm_mul_ps(c, vRow1);
        d = _mm_mul_ps(d, vRow1);
        c = _mm_add_ps(c, a);
        d = _mm_add_ps(d, b);
        a = _mm_load_ss(pVectors + 2);
        b = _mm_load_ss(pVectors + 6);
        a = _mm_shuffle_ps(a, a, 0);
        b = _mm_shuffle_ps(b, b, 0);
        a = _mm_mul_ps(a, vRow2);
        b = _mm_mul_ps(b, vRow2);
        a = _mm_add_ps(a, c);
        b = _mm_add_ps(b, d);
        pVectors += 8;
        _mm_storeu_ps(pVectors - 8, a);
        _mm_storeu_ps(pVectors - 4, b);
    }
}
// Vectors in memory: where the first is, how many and how far apart.
struct Vectors_140FF7D50
{
    float* pData;                           // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};
struct Streams_140FF7D50
{
    unsigned int nHas;                      // 0x00: which streams there are, a bit for each
    Vectors_140FF7D50 a[6];                 // 0x08

    __forceinline bool Has(int n) const { return ((nHas >> n) & 1) != 0; }
};

__forceinline void Store(float* p, const __m128 v)
{
    _mm_storel_pi((__m64*)p, v);
    _mm_store_ss(p + 2, _mm_movehl_ps(v, v));
}
__forceinline __m128 Point(const __m128 v0, const __m128 v1, const __m128 v2, const __m128 v3, const __m128 v)
{
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0xAA), v2), _mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), v0)),
        _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), v1), v3));
}
__forceinline __m128 Direction(const __m128 v0, const __m128 v1, const __m128 v2, const __m128 v)
{
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0xAA), v2), _mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), v0)),
        _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), v1));
}
// The points that stand right after each other, two at a time with a prefetch ahead.
__forceinline void Points(const __m128 w0, const __m128 w1, const __m128 w2, const __m128 w3, float* pVectors, unsigned int nCount)
{
    const __m128 &v3 = w3, &v2 = w2, &v1 = w1, &v0 = w0;
    if (nCount & 1)
    {
        Store(pVectors, Point(v0, v1, v2, v3, _mm_loadu_ps(pVectors)));
        pVectors += 4;
    }
    for (unsigned int nPairs = nCount >> 1; nPairs; --nPairs)
    {
        __m128 a = _mm_load_ss(pVectors);
        __m128 b = _mm_load_ss(pVectors + 4);
        _mm_prefetch((const char*)(pVectors + 12), _MM_HINT_NTA);
        __m128 c = _mm_load_ss(pVectors + 1);
        __m128 d = _mm_load_ss(pVectors + 5);
        c = _mm_shuffle_ps(c, c, 0);
        d = _mm_shuffle_ps(d, d, 0);
        c = _mm_mul_ps(c, v1);
        d = _mm_mul_ps(d, v1);
        a = _mm_shuffle_ps(a, a, 0);
        b = _mm_shuffle_ps(b, b, 0);
        a = _mm_mul_ps(a, v0);
        b = _mm_mul_ps(b, v0);
        a = _mm_add_ps(a, c);
        b = _mm_add_ps(b, d);
        c = _mm_load_ss(pVectors + 2);
        d = _mm_load_ss(pVectors + 6);
        c = _mm_shuffle_ps(c, c, 0);
        d = _mm_shuffle_ps(d, d, 0);
        c = _mm_mul_ps(c, v2);
        d = _mm_mul_ps(d, v2);
        c = _mm_add_ps(c, a);
        d = _mm_add_ps(d, b);
        c = _mm_add_ps(c, v3);
        d = _mm_add_ps(d, v3);
        pVectors += 8;
        _mm_storeu_ps(pVectors - 8, c);
        _mm_storeu_ps(pVectors - 4, d);
    }
}
struct Row_140FF7D50
{
    float x, y, z, w;

    __forceinline Row_140FF7D50() {}
};
// The matrix as the function keeps it.
struct alignas(16) Local_140FF7D50
{
    Row_140FF7D50 v0, v1, v2, v3;

    __forceinline Local_140FF7D50(const __m128 a, const __m128 b, const __m128 c, const __m128 d)
    {
        _mm_storeu_ps(&v1.x, b);
        _mm_storeu_ps(&v0.x, a);
        _mm_storeu_ps(&v2.x, c);
        _mm_storeu_ps(&v3.x, d);
    }
};
__forceinline bool Any(const __m128 v) { return _mm_movemask_ps(v) != 0; }
__forceinline __m128 Far(const __m128 a, const __m128 b, const __m128 vEps) { return _mm_cmplt_ps(vEps, _mm_and_ps(_mm_sub_ps(a, b), g_00000001415E6BF0)); }

// Turns and moves the streams that a set of vectors has: the points by the whole matrix, the directions by its rotation. A matrix that
// changes nothing leaves them alone.
// Copied-in: the body of 0x140FF7D50, so that the compiler knows which registers it leaves alone.
// 0x0000000140FF7D50
static __declspec(noinline) void sub_0000000140FF7D50(const Matrix_140FF8750* pMatrix, const Streams_140FF7D50* pStreams)
{
    const __m128 v0 = _mm_load_ps(pMatrix->a[0]);
    const __m128 v1 = _mm_load_ps(pMatrix->a[1]);
    const __m128 v2 = _mm_load_ps(pMatrix->a[2]);
    const __m128 v3 = _mm_loadu_ps(pMatrix->a[3]);
    const Local_140FF7D50 m(v0, v1, v2, v3);
    const __m128 vY = _mm_shuffle_ps(g_00000001415E6B80, g_00000001415E6B80, 0x93);
    const __m128 vZ = _mm_shuffle_ps(g_00000001415E6B80, g_00000001415E6B80, 0x4E);
    const __m128 vW = _mm_shuffle_ps(g_00000001415E6B80, g_00000001415E6B80, 0x39);
    const bool bMoves = Any(_mm_cmpneq_ps(vW, v3));
    const __m128 vEps = _mm_set1_ps(1e-6f);
    bool bTurns = false;
    if (!bMoves || (pStreams->nHas & 0x26) != 0)
        bTurns = Any(_mm_or_ps(_mm_or_ps(Far(v0, g_00000001415E6B80, vEps), Far(v1, vY, vEps)), Far(v2, vZ, vEps)));
    if (bMoves || bTurns)
    {
        if (pStreams->Has(0))
        {
            const Vectors_140FF7D50 t = pStreams->a[0];
            if (t.nStride == 16)
                Points(v0, v1, v2, v3, t.pData, t.nCount);
            else
            {
                float* p = t.pData;
                for (unsigned int n = t.nCount; n; --n, p = (float*)((char*)p + t.nStride))
                    Store(p, Point(v0, v1, v2, v3, _mm_loadu_ps(p)));
            }
        }
        if (bTurns)
        {
            if (pStreams->Has(1))
            {
                const Vectors_140FF7D50 t = pStreams->a[1];
                if (t.nStride == 16)
                    sub_0000000140FF8750((const Matrix_140FF8750*)&m, t.pData, t.nCount);
                else
                {
                    float* p = t.pData;
                    for (unsigned int n = t.nCount; n; --n, p = (float*)((char*)p + t.nStride))
                        Store(p, Direction(v0, v1, v2, _mm_loadu_ps(p)));
                }
            }
            if (pStreams->Has(2))
            {
                const Vectors_140FF7D50 t = pStreams->a[2];
                unsigned int n = t.nCount;
                const unsigned long long nStride = t.nStride;
                for (float* p = t.pData; n; --n, p = (float*)((char*)p + nStride))
                    Store(p, Direction(v0, v1, v2, _mm_loadu_ps(p)));
            }
            if (pStreams->Has(5))
            {
                const Vectors_140FF7D50 t = pStreams->a[5];
                if (t.nStride == 16)
                    sub_0000000140FF8750((const Matrix_140FF8750*)&m, t.pData, t.nCount);
                else
                {
                    float* p = t.pData;
                    for (unsigned int n = t.nCount; n; --n, p = (float*)((char*)p + t.nStride))
                        Store(p, Direction(v0, v1, v2, _mm_loadu_ps(p)));
                }
            }
        }
    }
}
struct Shape_140FCC1C0
{
    char a00[0x60];
    float fRadius;                          // 0x60
    float f64;                              // 0x64
    float fInnerRadius;                     // 0x68
};
bool sub_0000000140FCC3C0(Context_140FDBB60* pContext, const Points_140FDBB60* pPoints);   // 0x0000000140FCC3C0
bool sub_0000000140FCED30(Shape_140FCC1C0* pShape, const Rows_140FCC1C0* pPlace, Context_140FDBB60* pContext);   // 0x0000000140FCED30
// iblis: differs its own definition takes the shape, the matrix and the context; the other unit only takes its address
bool sub_0000000140FCC720(Shape_140FCC1C0* pShape, Context_140FDBB60* pContext, const Points_140FDBB60* pPoints);   // 0x0000000140FCC720
bool sub_0000000140FCCD90(Shape_140FCC1C0* pShape, Context_140FDBB60* pContext);   // 0x0000000140FCCD90
typedef Rows_140FCC1C0::Row Row_140FCC1C0;

// Makes points inside a shape, or on it when it has no inside: first their directions, where they are asked for, then the points, which
// it turns into the current coordinate frame.
// 0x0000000140FCC1C0
bool sub_0000000140FCC1C0(Shape_140FCC1C0* pShape, const Rows_140FCC1C0* pPlace, Context_140FDBB60* pContext)
{
    if (!(pShape->fRadius > pShape->fInnerRadius))
        return sub_0000000140FCED30(pShape, pPlace, pContext);
    Points_140FDBB60 tPoints = pContext->tPositions;
    if (!pContext->tNormals.IsEmpty())
    {
        if (!sub_0000000140FCC3C0(pContext, &pContext->tNormals))
            return false;
        if (tPoints.IsEmpty())
        {
            tPoints.pData = pContext->tNormals.pData;
            tPoints.nCount = pContext->tNormals.nCount;
            tPoints.nStride = pContext->tNormals.nStride;
        }
    }
    // The rows that hold the current coordinate frame's axes.
    int aAxes[3];
    for (int i = 0; i < 3; ++i)
        aAxes[i] = (&g_0000000141C37830[g_0000000141E75CBC].nValue)[i];
    int aSizes[3];
    for (int i = 0; i < 3; ++i)
        aSizes[i] = abs(aAxes[i]);
    unsigned int aRows[3];
    for (int i = 0; i < 3; ++i)
        aRows[i] = aSizes[i] - 1;
    Matrix_140FCC1C0 tPlace;
    _mm_store_ps(&tPlace.r[0].x, _mm_load_ps(&pPlace->r[aRows[0]].x));
    (Row_140FCC1C0&)tPlace.r[1] = pPlace->r[aRows[1]];
    (Row_140FCC1C0&)tPlace.r[2] = pPlace->r[aRows[2]];
    (Row_140FCC1C0&)tPlace.r[3] = pPlace->r[3];
    bool bMade = true;
    if (pContext->nPrimitive != 0)
    {
        if (!tPoints.IsEmpty())
            bMade = sub_0000000140FCC720(pShape, pContext, &tPoints);
        else
            bMade = sub_0000000140FCCD90(pShape, pContext);
        sub_0000000140FF7D50((const Matrix_140FF8750*)&tPlace, (const Streams_140FF7D50*)pContext);
    }
    return bMade;
}
