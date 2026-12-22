#include <intrin.h>

struct Source_140FE0CE0
{
    void* p00;
    unsigned int nCount;                    // 0x08
};
struct Target_140FE0CE0
{
    unsigned char* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    Target_140FE0CE0() {}
    Target_140FE0CE0(unsigned char* p, unsigned int n) : pData(p), nCount(n) {}
    Target_140FE0CE0(unsigned char* p, unsigned int n, unsigned int s) : pData(p), nCount(n), nStride(s) {}
};
struct Vec3_140FE0CE0
{
    float v[3];
};
struct Vec4_140FE0CE0
{
    float v[4];
};
struct Curve_140FE0CE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void SampleA(const Source_140FE0CE0* pSource, Target_140FE0CE0* pTarget);   // slot 3
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void SampleB(const Source_140FE0CE0* pSource, Target_140FE0CE0* pTarget);   // slot 7
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void SampleC(void* pExtra, const Source_140FE0CE0* pSource, Target_140FE0CE0* pTarget);   // slot 11
};

// The first three values and a zero.
inline __m128 WithoutW(__m128 v)
{
    return _mm_shuffle_ps(v, _mm_shuffle_ps(_mm_set_ss(0.0f), v, 0xE4), 0x24);
}

inline unsigned int CountBits(unsigned int n)
{
    n = (n & 0x55555555) + ((n >> 1) & 0x55555555);
    n = (n & 0x33333333) + ((n >> 2) & 0x33333333);
    n = (n & 0x0F0F0F0F) + ((n >> 4) & 0x0F0F0F0F);
    n += n >> 8;
    n += n >> 16;
    return n & 0xFF;
}

// Samples the wanted channels one after another, twelve bytes a sample, and then spreads each out in place, from its
// end, to sixteen with a zero behind the three values.
// 0x0000000140FE0CE0
void sub_0000000140FE0CE0(Curve_140FE0CE0* pCurve, void* pExtra, const Source_140FE0CE0* pSource, unsigned char* pOut, unsigned int nStride, unsigned int nChannels)
{
    Target_140FE0CE0 tTarget;
    unsigned int nChannel = 0;
    if (nChannels & 1)
    {
        Target_140FE0CE0 tTarget(pOut + nChannel++ * nStride, pSource->nCount, 12);
        pCurve->SampleA(pSource, &tTarget);
    }
    if (nChannels & 2)
    {
        const unsigned int nOffset = nChannel++ * nStride;
        Target_140FE0CE0 tTarget(pOut + nOffset, pSource->nCount, 12);
        pCurve->SampleB(pSource, &tTarget);
    }
    if (nChannels & 4)
    {
        Target_140FE0CE0 tTarget(pOut + nChannel++ * nStride, pSource->nCount);
        pCurve->SampleC(pExtra, pSource, &tTarget);
    }
    const unsigned int nUsed = CountBits(nChannels);
    for (unsigned int i = 0; i < nUsed; ++i)
    {
        unsigned char* const pChannel = pOut + i * nStride;
        Vec3_140FE0CE0* const pPoints = reinterpret_cast<Vec3_140FE0CE0*>(pChannel);
        const unsigned int nCount = pSource->nCount;
        const Vec3_140FE0CE0* pFrom = pPoints + nCount - 1;
        Vec4_140FE0CE0* pTo = reinterpret_cast<Vec4_140FE0CE0*>(pChannel) + nCount;
        for (; pFrom >= pPoints; --pFrom)
        {
            --pTo;
            _mm_storeu_ps(pTo->v, WithoutW(_mm_loadu_ps(pFrom->v)));
        }
    }
}
