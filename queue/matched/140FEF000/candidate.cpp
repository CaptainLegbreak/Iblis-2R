// For each query finds the moments in its time span: which query, how far into the span (at most 1) and the value
// interpolated to there.
#include <xmmintrin.h>
template<class T> struct Stream_140FEF000
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline T& operator[](unsigned int i) const { return *(T*)(pData + i * nStride); }
};
template<class T> __forceinline T ReadOnce(const T& r) { const T n = r; for (int nOnce = 1; nOnce; --nOnce) {} return n; }
template<class T> __forceinline T Snapshot(const T& v) { T r = v; const T& q = r; return q; }
struct Times_140FEF000
{
    char unk0x00[0x28];
    float* pTimes;                          // 0x28
    unsigned int nTimes;                    // 0x30
};

// 0x0000000140FEF000
void sub_0000000140FEF000(const Times_140FEF000* pThis, const Stream_140FEF000<float>* pStarts, const Stream_140FEF000<float>* pEnds,
    const Stream_140FEF000<float>* pDeltas, const Stream_140FEF000<float>* pOffsets, const Stream_140FEF000<float>* pBases,
    const Stream_140FEF000<unsigned int>* pFirsts, const Stream_140FEF000<unsigned int>* pLasts, int** ppQuery, float** ppFraction, float** ppValue)
{
    unsigned int nOut = 0;
    for (unsigned int i = 0; i < pFirsts->nCount; ++i)
    {
        const unsigned int nFirst = (*pFirsts)[i];
        const unsigned int nLast = (*pLasts)[i];
        if (nLast - nFirst == 0)
            continue;
        const float fStart = (*pStarts)[i];
        const float fEnd = (*pEnds)[i];
        const float fBase = (*pBases)[i];
        const float fTo = fBase + (*pDeltas)[i];
        const float fFrom = fBase + (*pOffsets)[i];
        for (unsigned int j = nFirst; j < pThis->nTimes; ++j)
        {
            const float fTime = pThis->pTimes[j];
            if (fTime >= fStart && fEnd > fTime)
            {
                (*ppQuery)[nOut] = i;
                const float fFraction = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss((fTime - fStart) / (fEnd - fStart)), _mm_set_ss(1.0f)));
                (*ppFraction)[nOut] = fFraction;
                (*ppValue)[nOut] = (fTo - fFrom) * fFraction + fFrom;
                ++nOut;
            }
        }
    }
}
