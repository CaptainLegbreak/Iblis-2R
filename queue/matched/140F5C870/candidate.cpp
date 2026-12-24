#include <intrin.h>

struct Source_140F5C870
{
    void* p00;
    unsigned int nCount;                    // 0x08
};
struct Target_140F5C870
{
    unsigned char* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    Target_140F5C870() {}
    Target_140F5C870(unsigned char* p, unsigned int n) : pData(p), nCount(n) {}
    Target_140F5C870(unsigned char* p, unsigned int n, unsigned int s) : pData(p), nCount(n), nStride(s) {}
};
struct Point_140F5C870
{
    float v[2];
};
struct Pair_140F5C870
{
    float v[4];
};
struct Curve_140F5C870
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void SampleA(const Source_140F5C870* pSource, Target_140F5C870* pTarget);   // slot 4
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void SampleB(const Source_140F5C870* pSource, Target_140F5C870* pTarget);   // slot 8
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void SampleC(void* pExtra, const Source_140F5C870* pSource, Target_140F5C870* pTarget);   // slot 12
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
// 0x0000000140F5C870
void sub_0000000140F5C870(Curve_140F5C870* pCurve, void* pExtra, const Source_140F5C870* pSource, unsigned char* pOut, unsigned int nStride, unsigned int nChannels)
{
    Target_140F5C870 tTarget;
    unsigned int nChannel = 0;
    if (nChannels & 1)
    {
        Target_140F5C870 tTarget(pOut + nChannel++ * nStride, pSource->nCount, 8);
        pCurve->SampleA(pSource, &tTarget);
    }
    if (nChannels & 2)
    {
        const unsigned int nOffset = nChannel++ * nStride;
        Target_140F5C870 tTarget(pOut + nOffset, pSource->nCount, 8);
        pCurve->SampleB(pSource, &tTarget);
    }
    if (nChannels & 4)
    {
        Target_140F5C870 tTarget(pOut + nChannel++ * nStride, pSource->nCount);
        pCurve->SampleC(pExtra, pSource, &tTarget);
    }
    const unsigned int nUsed = CountBits(nChannels);
    for (unsigned int i = 0; i < nUsed; ++i)
    {
        unsigned char* const pChannel = pOut + i * nStride;
        Point_140F5C870* const pPoints = reinterpret_cast<Point_140F5C870*>(pChannel);
        Pair_140F5C870* const pPairs = reinterpret_cast<Pair_140F5C870*>(pChannel);
        const unsigned int nCount = pSource->nCount;
        const Point_140F5C870* pFrom = pPoints + nCount;
        Pair_140F5C870* pTo = pPairs + nCount;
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
