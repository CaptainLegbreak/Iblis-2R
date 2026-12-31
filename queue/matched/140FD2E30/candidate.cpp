#include <xmmintrin.h>
// The body of a function this one calls, kept in this unit so the compiler knows which registers it leaves alone, as the link did.
namespace Known_140FF7D50
{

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

}
struct Range_140FD2E30
{
    void* pData;            // 0x00
    unsigned int nCount;    // 0x08
    unsigned int nExtra;    // 0x0C

    __forceinline bool Has() const { return pData && nCount; }
    __forceinline void Set(const Range_140FD2E30& tOther)
    {
        pData = tOther.pData;
        nCount = tOther.nCount;
        nExtra = tOther.nExtra;
    }
};
struct Object_140FD2E30
{
    int n00;
    int nKind;                    // 0x04
    char pad08[0x68 - 8];
    Range_140FD2E30 tRange;       // 0x68
    Range_140FD2E30 tOverride;    // 0x78
};
struct Context_140FD30A0;
struct Listener_140FD30A0;
struct Object_140FD30A0;
struct Range_140FD30A0;
bool sub_0000000140FD30A0(Context_140FD30A0* pContext, Listener_140FD30A0* pListener, Object_140FD30A0* pObject);   // 0x0000000140FD30A0
bool sub_0000000140FD1FA0(Object_140FD30A0* pObject, Range_140FD30A0* pOverride);   // 0x0000000140FD1FA0
struct Fade_140FD2A10;
struct Layers_140FD2A10;
struct Source_140FD2A10;
bool sub_0000000140FD2A10(Fade_140FD2A10* pFade, Layers_140FD2A10* pLayers, Source_140FD2A10* pSource);   // 0x0000000140FD2A10
struct Fade_140FD2E30
{
    char pad00[0x60];
    float fAmount;                // 0x60
    float fLimit;                 // 0x64
};
struct Listener_140FD2E30;
bool sub_0000000140FD2CE0(Fade_140FD2E30* pFade, Object_140FD2E30* pObject);   // 0x0000000140FD2CE0

// What is left when the fade still has room: true when the object has no handler id.
__forceinline bool Apply(Fade_140FD2E30* pFade, Listener_140FD2E30* pListener, Object_140FD2E30* pObject)
{
    Range_140FD2E30 tRange = pObject->tRange;
    if (pObject->tOverride.Has())
    {
        if (!sub_0000000140FD1FA0(reinterpret_cast<Object_140FD30A0*>(pObject), reinterpret_cast<Range_140FD30A0*>(&pObject->tOverride)))
            return false;
        if (!tRange.Has())
            tRange.Set(pObject->tOverride);
    }
    bool bResult = true;
    if (pObject->nKind)
    {
        if (tRange.Has())
            bResult = sub_0000000140FD2A10(reinterpret_cast<Fade_140FD2A10*>(pFade), reinterpret_cast<Layers_140FD2A10*>(pObject), reinterpret_cast<Source_140FD2A10*>(&tRange));
        else
            bResult = sub_0000000140FD2CE0(pFade, pObject);
        Known_140FF7D50::sub_0000000140FF7D50((const Known_140FF7D50::Matrix_140FF8750*)pListener, (const Known_140FF7D50::Streams_140FF7D50*)pObject);
    }
    return bResult;
}

// Fades an object's range, or the object's override when that is accepted and the range is empty, then tells the
// listener. A fade that has reached its limit is handed on.
// 0x0000000140FD2E30
bool sub_0000000140FD2E30(Fade_140FD2E30* pFade, Listener_140FD2E30* pListener, Object_140FD2E30* pObject)
{
    if (!(pFade->fAmount > pFade->fLimit))
        return sub_0000000140FD30A0(reinterpret_cast<Context_140FD30A0*>(pFade), reinterpret_cast<Listener_140FD30A0*>(pListener), reinterpret_cast<Object_140FD30A0*>(pObject));
    return Apply(pFade, pListener, pObject);
}
