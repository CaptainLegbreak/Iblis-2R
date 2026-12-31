#include <xmmintrin.h>

struct List_140F95A80
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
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
    __forceinline Bounds_140FF60F0(const Bounds_140FF60F0& t) { *this = t; }
    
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
void sub_0000000140FF65C0(void* pRandom, const List_140F95A80* pOut, const void* pMin, unsigned int nMinStride, const void* pMax, unsigned int nMaxStride);   // 0x0000000140FF65C0

// Fills a list with random numbers between a lower and an upper limit, which are one number each or one for each element.
// 0x0000000140FF6730
void sub_0000000140FF6730(void* pSource, const List_140F95A80* pList, void* pLower, unsigned int nLowerStride, void* pUpper, unsigned int nUpperStride, int nFirst, int nBounds)
{
    Random_140FF6730* const pRandom = static_cast<Random_140FF6730*>(pSource);
    const float* pMin = static_cast<const float*>(pLower);
    const float* pMax = static_cast<const float*>(pUpper);
    if (!pRandom->tLimits.IsEmpty())
    {
        Values_140FF60F0 tLower(pMin, pList->nCount, nLowerStride ? 4 : 0);
        Values_140FF60F0 tUpper(pMax, pList->nCount, nUpperStride ? 4 : 0);
        Bounds_140FF60F0 tBounds(pRandom->tLimits.pData, pRandom->tLimits.nCount);
        if (nFirst + nBounds != 0)
            tBounds = Bounds_140FF60F0(tBounds.pData + (unsigned int)nFirst, nBounds);
        sub_0000000140FF60F0(1, pList, &tLower, &tUpper, &tBounds);
    }
    else if ((nLowerStride | nUpperStride) == 0)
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
            __m128 f = _mm_load_ss(pMin);
            f = _mm_shuffle_ps(f, f, 0);
            aMin[0] = f;
            aMin[1] = f;
            aMin[2] = f;
            pMin = reinterpret_cast<const float*>(aMin);
            nMinStride = 0;
        }
        if (nUpperStride == 0)
        {
            __m128 f = _mm_load_ss(pMax);
            f = _mm_shuffle_ps(f, f, 0);
            aMax[0] = f;
            aMax[1] = f;
            aMax[2] = f;
            pMax = reinterpret_cast<const float*>(aMax);
            nMaxStride = 0;
        }
        sub_0000000140FF65C0(pSource, pList, pMin, nMinStride, pMax, nMaxStride);
    }
}
