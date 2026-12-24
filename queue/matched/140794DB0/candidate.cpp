#include <xmmintrin.h>

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);

void sub_0000000140794370(unsigned short* pDest, unsigned short nValue, unsigned int nCount);   // 0x0000000140794370
void sub_0000000140794420(unsigned int* pValues, unsigned int nValue, unsigned int nCount);   // 0x0000000140794420
void sub_0000000140794540(unsigned short* pDest, const unsigned short* pPattern, unsigned int nCount);   // 0x0000000140794540
void sub_0000000140794860(unsigned long long* begin, unsigned long long value, unsigned int count);   // 0x0000000140794860
void sub_00000001407949C0(unsigned int* pDest, const unsigned int* pPattern, unsigned int nCount);   // 0x00000001407949C0

// Fills nCount 16-byte elements: four at a time when 16-byte aligned, then one at a time.
inline void Fill16_140794DB0(char* pData, const void* pValue, unsigned int nCount)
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

// Fills nCount elements of nSize bytes (1, 2, 4, 6, 8, 12 or 16) with copies of the value at pValue.
// 0x0000000140794DB0
void sub_0000000140794DB0(void* pData, const void* pValue, unsigned int nCount, unsigned int nSize)
{
    switch (nSize)
    {
    case 1:
        memset(pData, *(const unsigned char*)pValue, nCount);
        return;
    case 2:
        sub_0000000140794370((unsigned short*)pData, *(const unsigned short*)pValue, nCount);
        return;
    case 4:
        sub_0000000140794420((unsigned int*)pData, *(const unsigned int*)pValue, nCount);
        return;
    case 6:
        sub_0000000140794540((unsigned short*)pData, (const unsigned short*)pValue, nCount);
        return;
    case 8:
        sub_0000000140794860((unsigned long long*)pData, *(const unsigned long long*)pValue, nCount);
        return;
    case 12:
        sub_00000001407949C0((unsigned int*)pData, (const unsigned int*)((void*)pValue), nCount);
        return;
    case 16:
        Fill16_140794DB0((char*)pData, pValue, nCount);
        return;
    }
}
