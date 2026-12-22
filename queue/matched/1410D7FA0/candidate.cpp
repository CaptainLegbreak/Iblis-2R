// Source by chat 2r-7a4c (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
// Multiplies every float of an array by a scale: four at a time with SSE while the data is 16-byte aligned, then
// one at a time for the rest.
#include <xmmintrin.h>

struct FloatArray_1410D7FA0
{
    float* pData;                           // 0x00
    unsigned int nCount;                    // 0x08

    void Scale(float fScale);
};

// 0x00000001410D7FA0
void FloatArray_1410D7FA0::Scale(float fScale)
{
    float* pValue = pData;
    float* const pEnd = pData + nCount;
    const __m128 vScale = _mm_set1_ps(fScale);
    if (((unsigned long long)pValue & 0xF) == 0)
    {
        for (; pValue <= pEnd - 4; pValue += 4)
            _mm_storeu_ps(pValue, _mm_mul_ps(_mm_loadu_ps(pValue), vScale));
    }
    for (; pValue < pEnd; ++pValue)
        *pValue *= fScale;
}
