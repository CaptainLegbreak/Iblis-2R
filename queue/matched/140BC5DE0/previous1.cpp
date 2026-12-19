extern "C" unsigned long long __cdecl strlen(const char* szText);
#pragma intrinsic(strlen)

static int CompareN_140BC5DE0(const char* szFirst, const char* szSecond, unsigned long long nCount)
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

// 0x0000000140BC5DE0
const char* sub_0000000140BC5DE0(const char* szText, const char* szPattern)
{
    unsigned long long nLength = strlen(szPattern);
    while (*szText)
    {
        if (CompareN_140BC5DE0(szText, szPattern, nLength) == 0)
        {
            return szText;
        }
        ++szText;
    }
    return 0;
}
