#include <emmintrin.h>

struct Simd4_140F78CA0
{
    __m128 a[4];
};
struct TypeInfo_140F78CA0
{
    int nKind;                              // 0x00
    char unk04[0x1C];
};
extern const TypeInfo_140F78CA0 g_000000014165B15C[];   // 0x000000014165B15C

struct F4
{
    __m128 v;
};
template<class T> __forceinline T Hold1(T v) { T r = v; T& q = r; return q; }
inline F4 LoadF(const __m128 t) { F4 r; r.v = _mm_loadu_ps(reinterpret_cast<const float*>(&t)); return r; }
inline __m128 Load(const __m128 t) { return _mm_loadu_ps(reinterpret_cast<const float*>(&t)); }
inline void Store(__m128& t, __m128 v) { _mm_storeu_ps(reinterpret_cast<float*>(&t), v); }
inline __m128i Int(__m128 t) { return _mm_castps_si128(t); }
inline __m128 Float(__m128i t) { return _mm_castsi128_ps(t); }
inline __m128i Select(__m128i tMask, __m128i a, __m128i b) { return _mm_or_si128(_mm_and_si128(a, tMask), _mm_andnot_si128(tMask, b)); }
inline __m128 Select(__m128 tMask, __m128 a, __m128 b) { return _mm_or_ps(_mm_and_ps(a, tMask), _mm_andnot_ps(tMask, b)); }

// Joins two pairs of smallest and largest values, each with the number of the element it came from: of equal values the
// larger number counts.
// 0x0000000140F78CA0
Simd4_140F78CA0* sub_0000000140F78CA0(Simd4_140F78CA0* pResult, const Simd4_140F78CA0& a, const Simd4_140F78CA0& b, int nType)
{
    Simd4_140F78CA0& tResult = *pResult;
    tResult = a;
    const __m128 a0 = Load(a.a[0]);
    const __m128 b0 = Load(b.a[0]);
    const __m128 a2 = Load(a.a[2]);
    const __m128 b2 = Load(b.a[2]);
    __m128 tLess, tMore, tSame0, tSame2;
    const int nKind = g_000000014165B15C[nType].nKind;
    if (nKind == 0x1F || nType == 0x24)
    {
        Store(tResult.a[2], _mm_max_ps(a2, b2));
        Store(tResult.a[0], _mm_min_ps(a0, b0));
        tLess = _mm_cmplt_ps(a0, b0);
        tSame0 = _mm_cmpeq_ps(b0, a0);
        tMore = _mm_cmplt_ps(b2, a2);
        tSame2 = _mm_cmpeq_ps(b2, a2); for (int nOnce = 1; nOnce; --nOnce) {}
    }
    else if (nKind == 0x19)
    {
        tLess = Float(_mm_cmpgt_epi32(Int(b0), Int(a0)));
        const __m128 tMin = Float(Select(Int(tLess), Int(a0), Int(b0)));
        tMore = Float(_mm_cmpgt_epi32(Int(a2), Int(b2)));
        const __m128 tMax = Float(Select(Int(tMore), Int(a2), Int(b2)));
        Store(tResult.a[0], tMin);
        Store(tResult.a[2], tMax);
        tSame0 = Float(_mm_cmpeq_epi32(Int(a0), Int(b0)));
        tSame2 = Float(_mm_cmpeq_epi32(Int(b2), Int(a2)));
    }
    else if (nKind == 1)
    {
        tLess = Float(_mm_cmpgt_epi32(Int(a0), Int(b0)));
        tMore = Float(_mm_cmpgt_epi32(Int(b2), Int(a2)));
        const __m128 tMin = Float(Select(Int(tLess), Int(a0), Int(b0)));
        const __m128 tMax = Float(Select(Int(tMore), Int(a2), Int(b2)));
        Store(tResult.a[0], tMin);
        Store(tResult.a[2], tMax);
        tSame0 = Float(_mm_cmpeq_epi32(Int(a0), Int(b0)));
        tSame2 = Float(_mm_cmpeq_epi32(Int(b2), Int(a2)));
    }
    const F4 a1 = LoadF(a.a[1]);
    const F4 b1 = LoadF(b.a[1]);
    const F4 a3 = LoadF(a.a[3]);
    const F4 b3 = LoadF(b.a[3]);
    const __m128 tLast1 = Float(Select(_mm_cmpgt_epi32(Int(a1.v), Int(b1.v)), Int(a1.v), Int(b1.v)));
    const __m128 tPick1 = Select(tLess, a1.v, b1.v);
    const __m128 tLast3 = Float(Select(_mm_cmpgt_epi32(Int(a3.v), Int(b3.v)), Int(a3.v), Int(b3.v)));
    const __m128 tPick3 = Select(tMore, a3.v, b3.v); for (int nOnce = 1; nOnce; --nOnce) {}
    Store(tResult.a[1], Select(tSame0, tLast1, tPick1));
    Store(tResult.a[3], Select(tSame2, tLast3, tPick3));
    return pResult;
}
