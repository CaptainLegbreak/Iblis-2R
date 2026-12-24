
#include <cstring>

static int CompareN_140B4BAA0(const char* szFirst, const char* szSecond, unsigned long long nCount)
{
    while (nCount--)
    {
        int nFirst = (unsigned char)*szFirst++;
        int nSecond = (unsigned char)*szSecond++;
        if (nFirst == 0 || nFirst != nSecond)
        {
            return nFirst - nSecond;
        }
    }
    return 0;
}

// 0x0000000140B4BAA0
const char* sub_0000000140B4BAA0(const char* szText, const char* szPattern)
{
    unsigned long long nLength = strlen(szPattern);
    while (*szText)
    {
        if (CompareN_140B4BAA0(szText, szPattern, nLength) == 0)
        {
            return szText;
        }
        ++szText;
    }
    return 0;
}
