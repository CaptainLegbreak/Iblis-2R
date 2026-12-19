// Reads a big-endian 4- or 8-byte floating-point value from a stream as a double. Bad arguments and values that
// are infinite or not a number give -2; a failed read gives the stream's error.
#include <math.h>
#include <float.h>

struct Stream_1407D99B0;
struct StreamVtbl_1407D99B0
{
    int (*pfnRead)(Stream_1407D99B0* pThis, long long nOffset, unsigned long long nSize, unsigned char* pBuffer);   // 0x00
};
struct Stream_1407D99B0
{
    const StreamVtbl_1407D99B0* pVtbl;
};

// 0x00000001407D99B0
int sub_00000001407D99B0(Stream_1407D99B0* pStream, long long nOffset, unsigned long long nSize, double* pValue)
{
    union
    {
        unsigned char aBytes[8];
        unsigned int nBits32;
        float fValue;
    } tBuffer;
    if (!pStream || nOffset < 0 || (nSize != 4 && nSize != 8))
        return -2;
    int nResult = pStream->pVtbl->pfnRead(pStream, nOffset, nSize, tBuffer.aBytes);
    if (nResult < 0)
        return nResult;
    double dValue;
    if ((int)nSize == 4)
    {
        unsigned int nBits = 0;
        for (int i = 0; i < 4; ++i)
            nBits = (nBits << 8) | tBuffer.aBytes[i];
        tBuffer.nBits32 = nBits;
        dValue = tBuffer.fValue;
        *pValue = dValue;
    }
    else
    {
        unsigned long long nBits = 0;
        for (int i = 0; i < 8; ++i)
            nBits = (nBits << 8) | tBuffer.aBytes[i];
        *(unsigned long long*)pValue = nBits;
        dValue = *pValue;
    }
    if (isinf(dValue) || _isnan(dValue))
        return -2;
    return 0;
}
