#include <string.h>

unsigned int sub_0000000140817BB0(const char* pText, unsigned int nLength, bool* pValue, unsigned int* pFlags);   // 0x0000000140817BB0
int sub_0000000140817CF0(const char* pText, unsigned int nLength, const char* szName, unsigned int* pFlags);   // 0x0000000140817CF0
void sub_0000000140806260(unsigned int* pFlags, void* p2, ...);   // 0x0000000140806260

inline void SkipBlanks(const char*& pText, const char* pEnd)
{
    while (pText < pEnd && (unsigned char)(*pText - 1) <= 0x1F)
        ++pText;
}

// Reads booleans separated by commas. Returns where it stopped, or null after clearing the values.
inline const char* ReadBools(bool* pValues, unsigned int nCount, const char* pText, const char* pEnd, unsigned int* pFlags)
{
    unsigned int nRead = sub_0000000140817BB0(pText, (unsigned int)(pEnd - pText), &pValues[0], pFlags);
    if (!nRead)
        goto L_fail;
    pText += nRead;
    SkipBlanks(pText, pEnd);
    for (unsigned int i = 1; i < nCount; ++i)
    {
        if (pText >= pEnd - 1 || *(pText++) != ',')
            goto L_fail;
        SkipBlanks(pText, pEnd);
        nRead = sub_0000000140817BB0(pText, (unsigned int)(pEnd - pText), &pValues[i], pFlags);
        if (!nRead)
            goto L_fail;
        pText += nRead;
        SkipBlanks(pText, pEnd);
    }
    return pText;

L_fail:
    for (unsigned int i = 0; i < nCount; ++i)
        pValues[i] = false;
    return nullptr;
}

// Reads a "boolN(..)" expression with nCount booleans. Returns the number of characters read, 0 on an error.
// 0x0000000140817EA0
unsigned int sub_0000000140817EA0(const char* pText, unsigned int nLength, bool* pValues, unsigned int nCount, const char* szName, void*, unsigned int* pFlags)
{
    const unsigned int nPrefix = 6;
    if (strncmp(pText, szName, nLength >= nPrefix ? nPrefix : nLength))
    {
        sub_0000000140806260(pFlags, (void*)"unexpected expression: \"%s\", expecting [%s];", pText, szName);
        return 0;
    }
    const char* pStart = pText + nPrefix;
    const char* pStop = ReadBools(pValues, nCount, pStart, pStart + nLength, pFlags);
    if (pStop && *pStop == ')')
        return (int)(pStop - pText + 1);
    return sub_0000000140817CF0(pText, nLength, szName, pFlags);
}
