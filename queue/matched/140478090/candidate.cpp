#include "D2Assert.h"
// Writes an int with a comma between every group of three digits (a leading '-' for negatives), or "*" when the
// grouped number would not fit in 127 characters (126 after a '-').
#include <string.h>

unsigned long long sub_0000000140B50430(char* pOut, unsigned long long nSize, int nValue);   // 0x0000000140B50430

// 0x0000000140478090
void sub_0000000140478090(char* szOut, int nValue)
{
    int nGroup = 0;
    int nMax = 128;
    if (nValue < 0)
    {
        *szOut++ = '-';
        nValue = -nValue;
        nMax = 127;
    }

    char szDigits[64];
    const unsigned long long nWritten = sub_0000000140B50430(szDigits, sizeof(szDigits), nValue);
    char* pDigits = szDigits;
    pDigits[nWritten < sizeof(szDigits) ? nWritten : 0] = '\0';

    const unsigned long long nLength = strlen(szDigits);
    const int nDigits = (int)nLength;
    const int nOutLength = nDigits + (nDigits - 1) / 3;
    if (nDigits && nOutLength >= 1 && nOutLength < nMax - 1)
    {
        int nOut = nOutLength;
        int nIn = nDigits;
        szOut[nOut] = '\0';
        while (nIn)
        {
            D2_ASSERT(nOut);
            szOut[--nOut] = szDigits[--nIn];
            if (++nGroup >= 3 && nLength > 3)
            {
                nGroup = 0;
                if (nOut > 0)
                    szOut[--nOut] = ',';
            }
        }
    }
    else
    {
        szOut[0] = '*';
        szOut[1] = '\0';
    }
}
