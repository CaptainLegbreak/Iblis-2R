#include <string.h>

struct Item_140E979B0
{
    unsigned int nKey;                  // 0x00
    unsigned int nValue;                // 0x04
};

struct __declspec(align(64)) Histogram_140E979B0
{
    int aLow[2][0x8C0];                 // 0x0000, 0x2300: bits 0-10 and 11-21
    int aHigh[0x400];                   // 0x4600: bits 22-31
};

// Sorts the items by key with a three-pass 11/11/10-bit radix sort; the result ends up in pTemp.
// 0x0000000140E979B0
void sub_0000000140E979B0(Item_140E979B0* pBegin, Item_140E979B0* pEnd, Item_140E979B0* pTemp)
{
    unsigned int nCount = (unsigned int)(pEnd - pBegin);
    if (!nCount)
        return;

    Histogram_140E979B0 tHistogram;
    memset(&tHistogram, 0, sizeof(tHistogram));

    for (int i = 0; (unsigned int)i < nCount; ++i)
    {
        unsigned int nKey = pBegin[i].nKey;
        ++tHistogram.aLow[0][nKey & 0x7FF];
        ++tHistogram.aLow[1][(nKey >> 11) & 0x7FF];
        ++tHistogram.aHigh[nKey >> 22];
    }

    for (unsigned int nPass = 0; nPass < 2; ++nPass)
    {
        int nSum = 0;
        for (int j = 0; j < 0x800; ++j)
        {
            int n = tHistogram.aLow[nPass][j];
            tHistogram.aLow[nPass][j] = nSum;
            nSum += n;
        }
    }
    {
        int nSum = 0;
        for (int j = 0; j < 0x400; ++j)
        {
            int n = tHistogram.aHigh[j];
            tHistogram.aHigh[j] = nSum;
            nSum += n;
        }
    }

    for (int i = 0; (unsigned int)i < nCount; ++i)
        pTemp[tHistogram.aLow[0][pBegin[i].nKey & 0x7FF]++] = pBegin[i];
    for (int i = 0; (unsigned int)i < nCount; ++i)
        pBegin[tHistogram.aLow[1][(pTemp[i].nKey >> 11) & 0x7FF]++] = pTemp[i];
    for (int i = 0; (unsigned int)i < nCount; ++i)
        pTemp[tHistogram.aHigh[pBegin[i].nKey >> 22]++] = pBegin[i];
}
