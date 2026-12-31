// iblis: fp:fast
#include <emmintrin.h>

struct List_140F95A80
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
};
struct Stream_140F95A80
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};
struct Values_140FF60F0
{
    const float* pData;                     // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0c

    __forceinline Values_140FF60F0(const float* p, unsigned int n, unsigned int s) : pData(p), nCount(n), nStride(s) {}
};
struct Bounds_140FF60F0
{
    const float* pData;                     // 0x00
    unsigned int nCount;                    // 0x08

    __forceinline Bounds_140FF60F0(const float* p, unsigned int n) : pData(p), nCount(n) {}
    __forceinline bool IsEmpty() const { if (!pData) return true; return nCount == 0; }
};
void sub_0000000140FF60F0(unsigned int nComponents, const List_140F95A80* pOut, const Values_140FF60F0* pMin, const Values_140FF60F0* pMax, const Bounds_140FF60F0* pBounds);   // 0x0000000140FF60F0
struct Generator_140FF6730
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Fill(const List_140F95A80* pOut, float fMin, float fMax);   // 0x38
};
struct Random_140FF6730
{
    Generator_140FF6730* pGenerator;        // 0x00
    Bounds_140FF60F0 tLimits;                // 0x08
};
void sub_0000000140FF65C0(void* pRandom, const List_140F95A80* pOut, const void* pFrom, unsigned int nFromStride, const void* pTo, unsigned int nToStride);   // 0x0000000140FF65C0

__forceinline bool AreEqual_140F95D10(const float* p)
{
    for (unsigned int i = 1; i < 4; ++i)
        if (p[0] != p[i])
            return false;
    return true;
}
__forceinline void Fill_140F95D10(Random_140FF6730* pRandom, const List_140F95A80* pList, const float* pMinIn, unsigned int nLowerStrideIn, const float* pMaxIn, unsigned int nUpperStrideIn)
{
    const float* pMin = pMinIn;
    const unsigned int nUpperStride = nUpperStrideIn;
    const unsigned int nLowerStride = nLowerStrideIn;
    const float* pMax = pMaxIn;
    if (!pRandom->tLimits.IsEmpty())
    {
        Values_140FF60F0 tLower(pMin, pList->nCount, nLowerStride ? 4 : 0);
        Values_140FF60F0 tUpper(pMax, pList->nCount, nUpperStride ? 4 : 0);
        Bounds_140FF60F0 tBounds(pRandom->tLimits.pData, pRandom->tLimits.nCount);
        sub_0000000140FF60F0(4, pList, &tLower, &tUpper, &tBounds);
    }
    else if ((nLowerStride | nUpperStride) == 0 && AreEqual_140F95D10(pMin) && AreEqual_140F95D10(pMax))
    {
        pRandom->pGenerator->Fill(pList, *pMin, *pMax);
    }
    else
    {
        __m128 aMin[3];
        __m128 aMax[3];
        unsigned int nMinStride = 0x30;
        unsigned int nMaxStride = 0x30;
        if (nLowerStride == 0)
        {
            const __m128 f = _mm_load_ps(pMin);
            aMin[0] = f;
            aMin[1] = f;
            aMin[2] = f;
            nMinStride = 0;
            pMin = reinterpret_cast<const float*>(aMin);
        
        }
        if (nUpperStride == 0)
        {
            const __m128 f = _mm_load_ps(pMax);
            aMax[0] = f;
            aMax[1] = f;
            aMax[2] = f;
            nMaxStride = 0;
            pMax = reinterpret_cast<const float*>(aMax);
        
        }
        sub_0000000140FF65C0(pRandom, pList, pMin, nMinStride, pMax, nMaxStride);
    }
}

// Fills a list of vectors with random numbers between a lower and an upper limit, which are one vector each or one for each element.
// 0x0000000140F95D10
void sub_0000000140F95D10(const List_140F95A80* pList, const Stream_140F95A80* pLower, const Stream_140F95A80* pUpper, void* pSource)
{
    List_140F95A80 tList = *pList;
    Stream_140F95A80 tLower = *pLower;
    Stream_140F95A80 tUpper = *pUpper;
    if (tList.nCount)
    {
        List_140F95A80 tScaled;
        tScaled.pData = tList.pData;
        tScaled.nCount = tList.nCount * 4;
        Fill_140F95D10(static_cast<Random_140FF6730*>(pSource), &tScaled, static_cast<const float*>(tLower.pData), tLower.nStride, static_cast<const float*>(tUpper.pData), tUpper.nStride);
    }
}
