#include <xmmintrin.h>

extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
// Fills nCount 16-byte elements: four at a time when 16-byte aligned, then one at a time.
inline void Fill16_1410881B0(char* pData, const void* pValue, unsigned int nCount)
{
    __m128 vValue = _mm_loadu_ps((const float*)pValue);
    char* pEnd = pData + (nCount << 4);
    char* pSavedEnd = pEnd;
    if (((unsigned long long)pData & 0xF) == 0)
    {
        pEnd -= 0x40;
        while (pData <= pEnd)
        {
            _mm_storeu_ps((float*)pData, vValue);
            _mm_storeu_ps((float*)(pData + 0x10), vValue);
            _mm_storeu_ps((float*)(pData + 0x20), vValue);
            _mm_storeu_ps((float*)(pData + 0x30), vValue);
            pData += 0x40;
        }
        while (pData < pSavedEnd)
        {
            _mm_storeu_ps((float*)pData, vValue);
            pData += 0x10;
        }
    }
    else
    {
        while (pData < pEnd)
        {
            _mm_storeu_ps((float*)pData, vValue);
            pData += 0x10;
        }
    }
}

// Values with a stride: 16 when there is one for each element, else one for all.
struct Stream_1410881B0
{
    const void* pData;                      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};
// Writes a stream of 16-byte values out: a copy when they differ, a fill when there is only one.
// 0x00000001410881B0
void sub_00000001410881B0(void* pDest, const Stream_1410881B0* pStream)
{
    if (pStream->nStride == 16)
        memcpy(pDest, pStream->pData, pStream->nCount * 16);
    else
        Fill16_1410881B0((char*)pDest, pStream->pData, pStream->nCount);
}
