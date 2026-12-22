#include <intrin.h>

struct Source_140FE0B40
{
    void* p00;
    unsigned int nCount;                    // 0x08
};
struct Target_140FE0B40
{
    unsigned char* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    Target_140FE0B40() {}
    Target_140FE0B40(unsigned char* p, unsigned int n) : pData(p), nCount(n) {}
    Target_140FE0B40(unsigned char* p, unsigned int n, unsigned int s) : pData(p), nCount(n), nStride(s) {}
};
struct Point_140FE0B40
{
    float v[2];
};
struct Pair_140FE0B40
{
    float v[4];
};
struct Curve_140FE0B40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void SampleA(const Source_140FE0B40* pSource, Target_140FE0B40* pTarget);   // slot 4
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void SampleB(const Source_140FE0B40* pSource, Target_140FE0B40* pTarget);   // slot 8
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void SampleC(void* pExtra, const Source_140FE0B40* pSource, Target_140FE0B40* pTarget);   // slot 12
};

inline unsigned int CountBits(unsigned int n)
{
    n = (n & 0x55555555) + ((n >> 1) & 0x55555555);
    n = (n & 0x33333333) + ((n >> 2) & 0x33333333);
    n = (n & 0x0F0F0F0F) + ((n >> 4) & 0x0F0F0F0F);
    n += n >> 8;
    n += n >> 16;
    return n & 0xFF;
}

// Samples the wanted channels one after another, eight bytes a sample, and then spreads each out in place, from its
// end, to sixteen: every sample next to the one that follows it, the last next to itself.
// 0x0000000140FE0B40
void sub_0000000140FE0B40(Curve_140FE0B40* pCurve, void* pExtra, const Source_140FE0B40* pSource, unsigned char* pOut, unsigned int nStride, unsigned int nChannels)
{
    Target_140FE0B40 tTarget;
    unsigned int nChannel = 0;
    if (nChannels & 1)
    {
        Target_140FE0B40 tTarget(pOut + nChannel++ * nStride, pSource->nCount, 8);
        pCurve->SampleA(pSource, &tTarget);
    }
    if (nChannels & 2)
    {
        const unsigned int nOffset = nChannel++ * nStride;
        Target_140FE0B40 tTarget(pOut + nOffset, pSource->nCount, 8);
        pCurve->SampleB(pSource, &tTarget);
    }
    if (nChannels & 4)
    {
        Target_140FE0B40 tTarget(pOut + nChannel++ * nStride, pSource->nCount);
        pCurve->SampleC(pExtra, pSource, &tTarget);
    }
    const unsigned int nUsed = CountBits(nChannels);
    for (unsigned int i = 0; i < nUsed; ++i)
    {
        unsigned char* const pChannel = pOut + i * nStride;
        Point_140FE0B40* const pPoints = reinterpret_cast<Point_140FE0B40*>(pChannel);
        Pair_140FE0B40* const pPairs = reinterpret_cast<Pair_140FE0B40*>(pChannel);
        const unsigned int nCount = pSource->nCount;
        const Point_140FE0B40* pFrom = pPoints + nCount;
        Pair_140FE0B40* pTo = pPairs + nCount;
        __m128 v = _mm_loadl_pi(_mm_setzero_ps(), reinterpret_cast<const __m64*>(pFrom - 1));
        pFrom -= 2;
        --pTo;
        _mm_storeu_ps(pTo->v, _mm_movelh_ps(v, v));
        for (; pFrom >= pPoints; --pFrom)
        {
            --pTo;
            _mm_storeu_ps(pTo->v, _mm_loadu_ps(pFrom->v));
        }
    }
}
