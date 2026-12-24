#include <errno.h>
long long sub_00000001414F3A64(const char* pString, char** ppEnd, int nBase);   // 0x00000001414F3A64
extern const unsigned char g_00000001415C29E0[];   // 0x00000001415C29E0

inline int IsSpace_140B26BA0(unsigned char ch)
{
    return ch < 0x80 ? g_00000001415C29E0[ch] & 8 : 0;
}

// Parses an unsigned 64-bit number after any leading spaces: 0 on success, 1 when it is out of range,
// 2 when there is no number or it is negative.
// 0x0000000140B26BA0
int sub_0000000140B26BA0(const char* pString, char** ppEnd, int nBase, unsigned long long* pValue)
{
    errno = 0;
    *pValue = 0;
    while (*pString && IsSpace_140B26BA0(*pString))
        ++pString;
    if (*pString == '-')
    {
        if (ppEnd)
            *ppEnd = (char*)pString;
        return 2;
    }
    char* pEnd;
    unsigned long long nValue = sub_00000001414F3A64(pString, &pEnd, nBase);
    if (ppEnd)
        *ppEnd = pEnd;
    if (errno == ERANGE)
        return 1;
    if (pString == pEnd)
        return 2;
    *pValue = nValue;
    return 0;
}
