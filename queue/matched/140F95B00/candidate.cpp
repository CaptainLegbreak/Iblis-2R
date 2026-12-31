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
void sub_0000000140FF65C0(void* pRandom, const List_140F95A80* pOut, const void* pMin, unsigned int nMinStride, const void* pMax, unsigned int nMaxStride);   // 0x0000000140FF65C0

__forceinline void Fill_140F95B00(Random_140FF6730* pRandom, const List_140F95A80* pList, const float* pMinIn, unsigned int nLowerStrideIn, const float* pMaxIn, unsigned int nUpperStrideIn)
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
        sub_0000000140FF60F0(2, pList, &tLower, &tUpper, &tBounds);
    }
    else if ((nLowerStride | nUpperStride) == 0 && pMin[0] == pMin[1] && pMax[0] == pMax[1])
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
            __m128 f = _mm_loadl_pi(_mm_setzero_ps(), (const __m64*)pMin);
            f = _mm_movelh_ps(f, f);
            aMin[0] = f;
            aMin[1] = f;
            aMin[2] = f;
            pMin = reinterpret_cast<const float*>(aMin);
            nMinStride = 0;
        }
        if (nUpperStride == 0)
        {
            __m128 f = _mm_loadl_pi(_mm_setzero_ps(), (const __m64*)pMax);
            f = _mm_movelh_ps(f, f);
            aMax[0] = f;
            aMax[1] = f;
            aMax[2] = f;
            pMax = reinterpret_cast<const float*>(aMax);
            nMaxStride = 0;
        }
        sub_0000000140FF65C0(pRandom, pList, pMin, nMinStride, pMax, nMaxStride);
    }
}

struct Handle_140F95B00
{
    Random_140FF6730* p;                    // 0x00
    __forceinline Handle_140F95B00(void* pSource) : p(static_cast<Random_140FF6730*>(pSource)) {}
};
// Fills a list of pairs with random numbers between a lower and an upper limit, which are one pair each or one for each element.
// 0x0000000140F95B00
void sub_0000000140F95B00(const List_140F95A80* pList, const Stream_140F95A80* pLower, const Stream_140F95A80* pUpper, void* pSource)
{
    List_140F95A80 tList = *pList;
    Stream_140F95A80 tLower = *pLower;
    Stream_140F95A80 tUpper = *pUpper;
    if (tList.nCount)
    {
        List_140F95A80 tScaled;
        tScaled.pData = tList.pData;
        tScaled.nCount = tList.nCount * 2;
        Fill_140F95B00(Handle_140F95B00(pSource).p, &tScaled, static_cast<const float*>(tLower.pData), tLower.nStride, static_cast<const float*>(tUpper.pData), tUpper.nStride);
    }
}
