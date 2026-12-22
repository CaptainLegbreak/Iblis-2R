#include <string.h>

const char* sub_000000014080C030(float* pResult, const char* szBegin, const char* szEnd);   // 0x000000014080C030
int sub_0000000140817CF0(const char* pText, unsigned int nLength, const char* szName, unsigned int* pFlags);   // 0x0000000140817CF0
void sub_0000000140806260(unsigned int* pFlags, void* p2, ...);   // 0x0000000140806260

// Reads numbers separated by commas. Returns where it stopped, or null after clearing the values.
inline const char* ReadNumbers(float* pValues, unsigned int nCount, const char* pText, const char* pEnd)
{
    const char* pStop = sub_000000014080C030(&pValues[0], pText, pEnd);
    if (!pStop)
        goto L_fail;
    for (unsigned int i = 1; i < nCount; ++i)
    {
        if (pStop >= pEnd - 1 || *pStop != ',')
            goto L_fail;
        pStop = sub_000000014080C030(&pValues[i], pStop + 1, pEnd);
        if (!pStop)
            goto L_fail;
    }
    return pStop;

L_fail:
    for (unsigned int i = 0; i < nCount; ++i)
        pValues[i] = 0;
    return nullptr;
}

// Reads a "floatN(..)" expression with nCount numbers. Returns the number of characters read, 0 on an error.
// 0x0000000140817D80
unsigned int sub_0000000140817D80(const char* pText, unsigned int nLength, float* pValues, unsigned int nCount, const char* szName, void*, unsigned int* pFlags)
{
    const unsigned int nPrefix = 7;
    if (strncmp(pText, szName, nLength >= nPrefix ? nPrefix : nLength))
    {
        sub_0000000140806260(pFlags, (void*)"unexpected expression: \"%s\", expecting [%s];", pText, szName);
        return 0;
    }
    const char* pStart = pText + nPrefix;
    const char* pStop = ReadNumbers(pValues, nCount, pStart, pStart + nLength);
    if (pStop && *pStop == ')')
        return (int)(pStop - pText + 1);
    return sub_0000000140817CF0(pText, nLength, szName, pFlags);
}
