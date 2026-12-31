#include <emmintrin.h>
struct Quat_140F8AAF0 { float x, y, z, w; };
struct Vec3_140F8AAF0 { float x, y, z; };
template <class T> struct Stream_140F8AAF0
{
    T* pData;                               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline T* Begin() const { return pData; }
    __forceinline T* End() const { return (T*)((char*)pData + (nStride ? nCount * nStride : (unsigned int)sizeof(T))); }
};
__forceinline __m128 Load(const float* p) { return _mm_load_ps(p); }
__forceinline __m128 Lo(const __m128 a, const __m128 b) { return _mm_castsi128_ps(_mm_unpacklo_epi32(_mm_castps_si128(a), _mm_castps_si128(b))); }
__forceinline __m128 Hi(const __m128 a, const __m128 b) { return _mm_castsi128_ps(_mm_unpackhi_epi32(_mm_castps_si128(a), _mm_castps_si128(b))); }
struct F
{
    __m128 m;
    __forceinline F() {}
    __forceinline F(const __m128 v) : m(v) {}
};
__forceinline F operator*(const F a, const F b) { return F(_mm_mul_ps(a.m, b.m)); }
__forceinline F operator+(const F a, const F b) { return F(_mm_add_ps(a.m, b.m)); }
__forceinline F operator-(const F a, const F b) { return F(_mm_sub_ps(a.m, b.m)); }
struct F3 { F x, y, z; };
struct F4 { F x, y, z, w; };
__forceinline F4 LoadFour(const float* p)
{
    const __m128 a = Lo(Load(p), Load(p + 4)), c = Lo(Load(p + 8), Load(p + 12)), b = Hi(Load(p), Load(p + 4)), d = Hi(Load(p + 8), Load(p + 12));
    F4 t; t.x = _mm_movelh_ps(a, c); t.y = _mm_movehl_ps(c, a); t.z = _mm_movelh_ps(b, d); t.w = _mm_movehl_ps(d, b);
    return t;
}
__forceinline void StoreThree(float* p, const F3& v)
{
    __m128 r, s, t; r = _mm_shuffle_ps(v.x.m, v.y.m, 0x88); t = _mm_shuffle_ps(v.z.m, v.x.m, 0xD8); s = _mm_shuffle_ps(v.y.m, v.z.m, 0xDD);
    __m128 a, b, c; a = _mm_shuffle_ps(r, t, 0x88); c = _mm_shuffle_ps(t, s, 0xDD); b = _mm_shuffle_ps(s, r, 0xD8);
    _mm_storeu_ps(p, a); _mm_storeu_ps(p + 4, b); _mm_storeu_ps(p + 8, c);
}
__forceinline F3 Axis(const F4& q, const F& vScale)
{
    F3 t; t.x = (q.x * q.z + q.w * q.y) * vScale; t.y = (q.y * q.z - q.x * q.w) * vScale; t.z = (F(_mm_set1_ps(0.5f)) - (q.x * q.x + q.y * q.y)) * vScale;
    return t;
}
// The third axis of each rotation, or the opposite one.
// 0x0000000140F8AAF0
void sub_0000000140F8AAF0(const Stream_140F8AAF0<Vec3_140F8AAF0>* pOut, const Stream_140F8AAF0<const Quat_140F8AAF0>* pIn, bool bOpposite)
{
    Vec3_140F8AAF0* p = (Vec3_140F8AAF0*)pOut->Begin();
    Vec3_140F8AAF0* pLast = pOut->End();
    Vec3_140F8AAF0* const pEnd = pLast;
    const Quat_140F8AAF0* q = (const Quat_140F8AAF0*)pIn->Begin();
    const float fScale = bOpposite ? -2.0f : 2.0f;
    const __m128 vScale = _mm_set1_ps(fScale);
    pLast -= 4;
    for (; p <= pLast; p += 4, q += 4)
    {
        StoreThree((float*)p, Axis(LoadFour((const float*)q), vScale));
    }
    for (; p < pEnd; ++p, ++q)
    {
        
        const __m128 v = Load((const float*)q);
        const __m128 x = v, z = _mm_shuffle_ps(v, v, 0xAA), y = _mm_shuffle_ps(v, v, 0x55), w = _mm_shuffle_ps(v, v, 0xFF);
        // non-original: an empty loop; without it the compiler unrolls this loop, which the image does not do
        for (int nNone = 0; nNone < 0; ++nNone) {}
        _mm_store_ss(&p->x, _mm_mul_ss(_mm_add_ss(_mm_mul_ss(z, x), _mm_mul_ss(y, w)), vScale));
        _mm_store_ss(&p->y, _mm_mul_ss(_mm_sub_ss(_mm_mul_ss(z, y), _mm_mul_ss(x, w)), vScale));
        _mm_store_ss(&p->z, _mm_mul_ss(_mm_sub_ss(_mm_set_ss(0.5f), _mm_add_ss(_mm_mul_ss(x, x), _mm_mul_ss(y, y))), vScale));
    }
}
