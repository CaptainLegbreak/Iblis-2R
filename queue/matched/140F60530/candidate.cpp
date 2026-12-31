#include <xmmintrin.h>
// A run of values with the distance between them in bytes; a distance of 0 repeats one value.
struct View
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    View(char* p, unsigned int nValues, unsigned int nDistance) : pData(p), nCount(nValues), nStride(nDistance) {}
    View(const View& t, unsigned int nFirst, unsigned int nLast) : pData(t.pData + (unsigned int)(t.nStride * nFirst)), nCount(nLast - nFirst), nStride(t.nStride) {}
    View(const View& t) = default;
    View Cut(unsigned int nFirst, unsigned int n) const { return View(pData + (unsigned int)(nFirst * nStride), n, nStride); }
};
struct Entry
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Sample(const View& tOut, const View& tPositions, const View& tNormals);   // 0x10
};
struct Id
{
    unsigned int nValue;
};
struct Provider
{
    virtual void Slot0();
    virtual Entry* Fallback();            // 0x08
    char unk0x08[0x20];
    Id tField;                              // 0x28
    char unk0x2C[0xC];
    bool b38;                               // 0x38
    bool b39;                               // 0x39
    bool b3A;                               // 0x3A
};
struct IdSpan
{
    const Id* pData;                        // 0x00
    unsigned int nCount;                    // 0x08
};
struct Pages
{
    char unk0x00[8];
    void* pContext;                         // 0x08
    char unk0x10[8];
    IdSpan tIds;                            // 0x18
    IdSpan Ids() const { return tIds; }
};
struct Stream
{
    char unk0x00[8];
    Pages* pPages;                          // 0x08
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60
Entry* sub_0000000140F67E30(Provider* pSelf, void* pContext, unsigned int nFirst, unsigned int nSecond);   // 0x0000000140F67E30
void sub_00000001407949C0(unsigned int* pDest, const unsigned int* pPattern, unsigned int nCount);   // 0x00000001407949C0
struct Unk1408DF570Quat
{
    float x, y, z, w;
};
typedef __declspec(align(16)) Unk1408DF570Quat Unk140950E60AlignedQuat;
extern Unk140950E60AlignedQuat g_0000000141C48F50;   // 0x0000000141C48F50
__forceinline bool SampleTo(const View& tOut, const View& tPositions, const View& tNormals, unsigned int nFirst, unsigned int nLast, Entry* pSampler)
{
    const View tOutCut(tOut, nFirst, nLast);
    const View tNormalsCut(tNormals, nFirst, nLast);
    const View tPositionsCut(tPositions, nFirst, nLast);
    pSampler->Sample(tOutCut, tPositionsCut, tNormalsCut);
    return true;
}
__forceinline void FillCut(const View& t, unsigned int nFirst, unsigned int nCount)
{
    const __m128 v = _mm_load_ps(&g_0000000141C48F50.x);
    const unsigned int nBytes = nCount * 16;
    char* p = t.pData + (unsigned int)(nFirst * t.nStride);
    char* pEnd = p + nBytes;
    char* pLast = pEnd;
    if (((unsigned __int64)p & 0xF) == 0)
    {
        pEnd -= 0x40;
        for (; p <= pEnd; p += 0x40)
        {
            _mm_store_ps((float*)p, v);
            _mm_store_ps((float*)(p + 0x10), v);
            _mm_store_ps((float*)(p + 0x20), v);
            _mm_store_ps((float*)(p + 0x30), v);
        }
        for (; p < pLast; p += 0x10)
            _mm_store_ps((float*)p, v);
    }
    else
    {
        for (; p < pEnd; p += 0x10)
            _mm_storeu_ps((float*)p, v);
    }
}
__forceinline void Fill(const View& t) { FillCut(t, 0, t.nCount); }
__forceinline void SampleTo2(const View& tOut, const View& tPositions, const View& tNormals, unsigned int nFirst, unsigned int nCount, Entry* pSampler)
{
    const View tOutCut(tOut.pData + (unsigned int)(tOut.nStride * nFirst), nCount, tOut.nStride);
    const View tNormalsCut(tNormals.pData + (unsigned int)(tNormals.nStride * nFirst), nCount, tNormals.nStride);
    const View tPositionsCut(tPositions.pData + (unsigned int)(tPositions.nStride * nFirst), nCount, tPositions.nStride);
    pSampler->Sample(tOutCut, tPositionsCut, tNormalsCut);
}
// Fills the output from the samplers that the points name by their ids; neighbours with the same sampler go to it in one call. Points
// without one, and providers that are switched off, give the default.
// 0x0000000140F60530
void sub_0000000140F60530(const View& tOut, Provider* pProvider, const View& tPositions, const View& tNormals, const Stream* pStream)
{
    const Pages* pPages = pStream ? pStream->pPages : nullptr;
    if (pProvider->b38)
    {
        const Id tField = pProvider->tField;
        if (!(tField.nValue != g_0000000141C48F60 && (pStream || pPages)))
        {
            Entry* pSampler = pProvider->Fallback();
            const unsigned int nCount = tOut.nCount;
            if (pSampler)
                SampleTo2(tOut, tPositions, tNormals, 0, nCount, pSampler);
            else
                FillCut(tOut, 0, nCount);
        }
        else
        {
            // Held in a struct and read through a reference: with a plain local the loop keeps its values in other registers.
            struct Held
            {
                unsigned int n;
            } tHeld;
            tHeld.n = tOut.nCount;
            unsigned int& nCount = tHeld.n;
            const IdSpan tIds = pPages->tIds;
            void* const pContext = pPages->pContext;
            Id tCurrent = tIds.pData[0];
            unsigned int nStart = 0;
            Entry* pCurrent = sub_0000000140F67E30(pProvider, pContext, tCurrent.nValue, tField.nValue);
            for (unsigned int i = 1; i < nCount; ++i)
            {
                const Id tId = tIds.pData[i];
                if (tId.nValue == tCurrent.nValue)
                    continue;
                Entry* pNext = sub_0000000140F67E30(pProvider, pContext, tId.nValue, tField.nValue);
                if (pNext == pCurrent)
                    continue;
                if (pCurrent)
                    SampleTo(tOut, tPositions, tNormals, nStart, i, pCurrent);
                else
                    FillCut(tOut, nStart, i - nStart);
                pCurrent = pNext;
                nStart = i;
                tCurrent = tId;
            }
            if (nStart != nCount)
            {
                if (pCurrent)
                    SampleTo2(tOut, tPositions, tNormals, nStart, nCount - nStart, pCurrent);
                else
                    FillCut(tOut, nStart, nCount - nStart);
            }
        }
    }
    else
        Fill(tOut);
}
