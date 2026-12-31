#include <emmintrin.h>
extern const __m128 g_00000001415E6840;   // 0x00000001415E6840
extern const __m128 g_00000001415E6850;   // 0x00000001415E6850
extern const __m128 g_00000001415E6860;   // 0x00000001415E6860
extern const __m128 g_00000001415E6BF0;   // 0x00000001415E6BF0
extern const __m128 g_00000001415E6C10;   // 0x00000001415E6C10
extern const __m128 g_00000001415E6C50;   // 0x00000001415E6C50

// Four lanes of floats or of 32-bit whole numbers.
struct Vec4
{
    __m128 m_v;
    __forceinline Vec4() {}
    __forceinline Vec4(__m128 v) : m_v(v) {}
    __forceinline Vec4(const Vec4& v) : m_v(v.m_v) {}
    __forceinline Vec4 XXXX() const { return Vec4(_mm_shuffle_ps(m_v, m_v, 0x00)); }
    __forceinline Vec4 YYYY() const { return Vec4(_mm_shuffle_ps(m_v, m_v, 0x55)); }
    __forceinline Vec4 ZZZZ() const { return Vec4(_mm_shuffle_ps(m_v, m_v, 0xAA)); }
    __forceinline Vec4 WWWW() const { return Vec4(_mm_shuffle_ps(m_v, m_v, 0xFF)); }
};
static __forceinline Vec4 operator+(const Vec4& a, const Vec4& b) { return Vec4(_mm_add_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator*(const Vec4& a, const Vec4& b) { return Vec4(_mm_mul_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator&(const Vec4& a, const Vec4& b) { return Vec4(_mm_and_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator|(const Vec4& a, const Vec4& b) { return Vec4(_mm_or_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 AddInt(const Vec4& a, const Vec4& b) { return Vec4(_mm_castsi128_ps(_mm_add_epi32(_mm_castps_si128(a.m_v), _mm_castps_si128(b.m_v)))); }
static __forceinline Vec4 SubInt(const Vec4& a, const Vec4& b) { return Vec4(_mm_castsi128_ps(_mm_sub_epi32(_mm_castps_si128(a.m_v), _mm_castps_si128(b.m_v)))); }
static __forceinline Vec4 ToFloat(const Vec4& a) { return Vec4(_mm_cvtepi32_ps(_mm_castps_si128(a.m_v))); }
static __forceinline Vec4 Ints(int n) { return Vec4(_mm_castsi128_ps(_mm_set1_epi32(n))); }
static __forceinline Vec4 operator^(const Vec4& a, const Vec4& b) { return Vec4(_mm_xor_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator<(const Vec4& a, const Vec4& b) { return Vec4(_mm_cmplt_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 AndNot(const Vec4& a, const Vec4& b) { return Vec4(_mm_andnot_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 ShiftLeft(const Vec4& a, int n) { return Vec4(_mm_castsi128_ps(_mm_slli_epi32(_mm_castps_si128(a.m_v), n))); }
static __forceinline Vec4 ToInt(const Vec4& a) { return Vec4(_mm_castsi128_ps(_mm_cvttps_epi32(a.m_v))); }
static __forceinline Vec4 Choose(Vec4 m, Vec4 a, Vec4 b) { return AndNot(m, b) | (m & a); }
static __forceinline Vec4 EqualInt(const Vec4& a, const Vec4& b) { return Vec4(_mm_castsi128_ps(_mm_cmpeq_epi32(_mm_castps_si128(a.m_v), _mm_castps_si128(b.m_v)))); }
static __forceinline Vec4 Horner(Vec4 x, Vec4 c2, Vec4 c1, Vec4 c0) { return (c2 * x + c1) * x + c0; }

// Sine and cosine together: folds the angle into an eighth of a turn, works out both series, then swaps and signs them.
struct SinCosFunctor
{
    __forceinline void Apply(Vec4 x, Vec4& vSin, Vec4& vCos) const
    {
        const Vec4 vTwoI = Ints(2);
        const Vec4 vZero = Vec4(_mm_setzero_ps());
        const Vec4 vSign = (const Vec4&)g_00000001415E6C10;
        const Vec4 vAbs = (const Vec4&)g_00000001415E6BF0;
        const Vec4 vOneI = Ints(1);
        const Vec4 vRed = (const Vec4&)g_00000001415E6840;
        const Vec4 a = x & vAbs;
        const Vec4 j = AndNot(vOneI, AddInt(ToInt(a * vRed.XXXX()), vOneI));
        const Vec4 y = ToFloat(j);
        const Vec4 r0 = y * vRed.YYYY() + a + y * vRed.ZZZZ() + y * vRed.WWWW();
        const Vec4 tIn = a < Vec4(g_00000001415E6860).WWWW();
        const Vec4 r = tIn & r0;
        const Vec4 tEq = EqualInt(vZero, j & vTwoI);
        const Vec4 m = Ints(-1) ^ tEq;
        const Vec4 sj = ShiftLeft(j, 29);
        const Vec4 sk = ShiftLeft(SubInt(j, vTwoI), 29);
        const Vec4 z = r * r;
        const Vec4 pc = Horner(z, Vec4(g_00000001415E6860).XXXX(), Vec4(g_00000001415E6860).YYYY(), Vec4(g_00000001415E6860).ZZZZ()) * (z * z);
        const Vec4 qc = pc + (Vec4(g_00000001415E6850).WWWW() * z + (const Vec4&)g_00000001415E6C50);
        const Vec4 ps = (z * Vec4(g_00000001415E6850).XXXX() + Vec4(g_00000001415E6850).YYYY()) * z + Vec4(g_00000001415E6850).ZZZZ();
        const Vec4 qs = r + ps * (z * r);
        const Vec4 es = Choose(m, qc, qs);
        const Vec4 ec = Choose(m, qs, qc);
        const Vec4 vSinSign = (x ^ sj) & vSign;
        const Vec4 vCosSign = AndNot(sk, vSign);
        const Vec4 os = es ^ vSinSign;
        const Vec4 oc = vCosSign ^ ec;
        vSin = os;
        vCos = oc;
    }
};

struct Float4
{
    float m[4];
};

// Sine and cosine of the first number of a vector, copied to all four lanes.
// 0x0000000140E91C40
void sub_0000000140E91C40(const Float4* pAngle, Float4* pSin, Float4* pCos)
{
    Vec4 vCos, vSin;
    SinCosFunctor().Apply(Vec4(_mm_loadu_ps(pAngle->m)).XXXX(), vSin, vCos);
    _mm_storeu_ps(pSin->m, vSin.m_v);
    _mm_storeu_ps(pCos->m, vCos.m_v);
}

