#include <errno.h>
long long sub_0000000141582184(const char* pString, char** ppEnd, int nBase);   // 0x0000000141582184
extern const unsigned char g_00000001416A8950[];   // 0x00000001416A8950

inline int IsSpace_140BA0B10(unsigned char ch)
{
    return ch < 0x80 ? g_00000001416A8950[ch] & 8 : 0;
}

// Parses an unsigned 64-bit number after any leading spaces: 0 on success, 1 when it is out of range,
// 2 when there is no number or it is negative.
// 0x0000000140BA0B10
int sub_0000000140BA0B10(const char* pString, char** ppEnd, int nBase, unsigned long long* pValue)
{
    errno = 0;
    *pValue = 0;
    while (*pString && IsSpace_140BA0B10(*pString))
        ++pString;
    if (*pString == '-')
    {
        if (ppEnd)
            *ppEnd = (char*)pString;
        return 2;
    }
    char* pEnd;
    unsigned long long nValue = sub_0000000141582184(pString, &pEnd, nBase);
    if (ppEnd)
        *ppEnd = pEnd;
    if (errno == ERANGE)
        return 1;
    if (pString == pEnd)
        return 2;
    *pValue = nValue;
    return 0;
}
