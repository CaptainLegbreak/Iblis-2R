// Copies single float samples into interleaved stereo, both channels alike; with a mask, only the samples whose flag is
// set. A stride of 0 repeats the first sample.
#include <intrin.h>
struct Output_140EDB7E0
{
    float* pSamples;                        // 0x00
    unsigned int nFrames;                   // 0x08
};
struct Input_140EDB7E0
{
    const float* pSamples;                  // 0x00
    unsigned int nFrames;                   // 0x08
    unsigned int nStride;                   // 0x0C
};
struct Mask_140EDB7E0
{
    const unsigned char* pFlags;            // 0x00
    unsigned int nFlags;                    // 0x08
    unsigned int nStride;                   // 0x0C
};
void sub_00000001408055E0(void* pOut, unsigned int nValue, unsigned int nCount);   // 0x00000001408055E0

// 0x0000000140EDB7E0
void sub_0000000140EDB7E0(const Output_140EDB7E0* pOutput, const Input_140EDB7E0* pInput, const Mask_140EDB7E0* pMask)
{
    const float* pIn = pInput->pSamples;
    if (!pIn)
        return;
    const unsigned int nInput = pInput->nFrames;
    if (nInput == 0)
        return;
    struct
    {
        float* p;
    } tOut;
    tOut.p = pOutput->pSamples;
    if (!tOut.p)
        return;
    const unsigned int nFrames = pOutput->nFrames;
    if (nFrames == 0)
        return;
    struct
    {
        bool b;
    } tMasked;
    tMasked.b = nFrames < nInput && pMask->pFlags && pMask->nFlags != 0 && pMask->nStride != 0;
    const unsigned int nStride = pInput->nStride;
    float* const pEnd = (float*)((char*)tOut.p + nFrames * 8);
    if (nStride == 0)
    {
        sub_00000001408055E0(tOut.p, *(const unsigned int*)pIn, nFrames * 2);
        return;
    }
    if (!tMasked.b)
    {
        if (nStride == 4)
        {
            if (tOut.p < pEnd && ((unsigned long long)tOut.p & 15))
            {
                const float f = *pIn++;
                tOut.p[0] = f;
                tOut.p[1] = f;
                tOut.p += 2;
            }
            if (tOut.p + 2 < pEnd && ((unsigned long long)pIn & 15) && !((unsigned long long)pIn & 7))
            {
                const __m128 t = _mm_loadu_ps(pIn);
                pIn += 2;
                _mm_stream_ps(tOut.p, _mm_unpacklo_ps(t, t));
                tOut.p += 4;
            }
            float* const pLast = pEnd - 8;
            if (!((unsigned long long)pIn & 15))
            {
                _ReadWriteBarrier();
                while (tOut.p <= pLast)
                {
                    const __m128 t = _mm_load_ps(pIn);
                    pIn += 4;
                    _mm_stream_ps(tOut.p, _mm_unpacklo_ps(t, t));
                    _mm_stream_ps(tOut.p + 4, _mm_unpackhi_ps(t, t));
                    tOut.p += 8;
                }
            }
            else
            {
                while (tOut.p <= pLast)
                {
                    const __m128 t = _mm_loadu_ps(pIn);
                    pIn += 4;
                    _mm_stream_ps(tOut.p, _mm_unpacklo_ps(t, t));
                    _mm_stream_ps(tOut.p + 4, _mm_unpackhi_ps(t, t));
                    tOut.p += 8;
                }
            }
        }
        while (tOut.p < pEnd)
        {
            const float f = *pIn;
            pIn = (const float*)((const char*)pIn + nStride);
            tOut.p[0] = f;
            tOut.p[1] = f;
            tOut.p += 2;
            _ReadWriteBarrier();
        }
        return;
    }
    const unsigned char* pFlag = pMask->pFlags;
    const unsigned int nFlagStride = pMask->nStride;
    while (tOut.p < pEnd)
    {
        if (*pFlag)
        {
            const float f = *pIn;
            tOut.p[0] = f;
            tOut.p[1] = f;
            tOut.p += 2;
        }
        pIn = (const float*)((const char*)pIn + nStride);
        pFlag += nFlagStride;
    }
}
