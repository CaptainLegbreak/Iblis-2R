#include <emmintrin.h>

struct Seeds_14107A750
{
    const unsigned int* pData;                  // 0x00
    unsigned int nCount;                        // 0x08

    Seeds_14107A750(const unsigned int* p, unsigned int n) : pData(p), nCount(n) {}
    bool Empty() const { return !pData || !nCount; }
    Seeds_14107A750 Sub(unsigned int o, unsigned int n) const { return Seeds_14107A750(pData + o, n); }
};
struct Bits_14107A750
{
    unsigned int* pData;                        // 0x00
    unsigned int nCount;                        // 0x08

    Bits_14107A750(unsigned int* p, unsigned int n) : pData(p), nCount(n) {}
};
struct Floats_14107A750
{
    float* pData;                               // 0x00
    unsigned int nCount;                        // 0x08
};

void sub_0000000141079AD0(unsigned int nMethod, const Bits_14107A750& tOut, const Seeds_14107A750& tSeeds);   // 0x0000000141079AD0

struct Generator_14107A750
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Fill(const Floats_14107A750& tOut);
};

struct Random_14107A750
{
    Generator_14107A750* pGenerator;            // 0x00
    Seeds_14107A750 tTable;                     // 0x08

    void Fill(unsigned int nMethod, const Floats_14107A750& tOut, unsigned int nOffset, unsigned int nCount);
};

inline __m128 ToFloats(__m128 v, __m128 tOne) { return _mm_sub_ps(_mm_or_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_castps_si128(v), 9)), tOne), tOne); }
inline __m128 ToFloats2(__m128 v, __m128i tOne) { return _mm_sub_ps(_mm_or_ps(_mm_castsi128_ps(_mm_srli_epi32(_mm_castps_si128(v), 9)), _mm_castsi128_ps(tOne)), _mm_castsi128_ps(tOne)); }
struct Get { float* p; };
inline void One(float*& p, __m128 tOne) { _mm_store_ss(p, ToFloats(_mm_load1_ps(p), tOne)); ++p; }
inline void Conv(float* p, __m128 tOne) { __m128 v = _mm_load1_ps(p); v = ToFloats(v, tOne); _mm_store_ss(p, v); }
inline void Conv4(float* p, __m128 tOne) { __m128 v = _mm_loadu_ps(p); v = ToFloats(v, tOne); _mm_storeu_ps(p, v); }
inline void Put(float* p, __m128 a, __m128 b, __m128 c) { _mm_storeu_ps(p, a); _mm_storeu_ps(p + 4, b); _mm_storeu_ps(p + 8, c); }
// Fills the span with random floats in [0, 1): from the seed table when there is one, else through the generator.
// 0x000000014107A750
void Random_14107A750::Fill(unsigned int nMethod, const Floats_14107A750& tOut, unsigned int nOffset, unsigned int nCount)
{
    if (!tTable.Empty())
    {
        Seeds_14107A750 tSeeds(tTable.pData, tTable.nCount);
        if (nOffset + nCount)
            tSeeds = tTable.Sub(nOffset, nCount);
        sub_0000000141079AD0(nMethod, Bits_14107A750(reinterpret_cast<unsigned int*>(tOut.pData), tOut.nCount), tSeeds);

        const __m128 tOne = _mm_castsi128_ps(_mm_set1_epi32(0x3F800000));
        float* p = tOut.pData;
        float* pEnd = p + tOut.nCount;
        for (; p <= pEnd - 12; p += 12)
        {
            __m128 v[3] = { _mm_loadu_ps(p), _mm_loadu_ps(p + 4), _mm_loadu_ps(p + 8) };
            for (int i = 0; i < 3; ++i)
                v[i] = _mm_castsi128_ps(_mm_srli_epi32(_mm_castps_si128(v[i]), 9));
            for (int i = 0; i < 3; ++i)
                v[i] = _mm_sub_ps(_mm_or_ps(v[i], tOne), tOne);
            for (int i = 0; i < 3; ++i)
                _mm_storeu_ps(p + 4 * i, v[i]);
        }
        for (unsigned long long n = 1; p < pEnd; p += n)
        {
            __m128 v = _mm_load_ss(p);
            v = _mm_shuffle_ps(v, v, 0);
            _mm_store_ss(p, ToFloats(v, tOne));
        }
    }
    else if (pGenerator)
        pGenerator->Fill(tOut);
}
