extern "C" unsigned __int64 strlen(const char* szText);
#pragma intrinsic(strlen)

// 0x0000000141436950
bool sub_0000000141436950(const char* szText, int nLength)
{
    if (nLength < 0)
    {
        nLength = (int)strlen(szText);
    }
    if ((unsigned int)(nLength - 1) > 7)
    {
        return false;
    }
    const __int64 nEnd = nLength;
    for (__int64 i = 0; i < nEnd; ++i)
    {
        const char c = szText[i];
        if ((unsigned char)(c - 'a') > 25 && (unsigned char)(c - 'A') > 25 && (unsigned char)(c - '0') > 9)
        {
            return false;
        }
    }
    return true;
}
