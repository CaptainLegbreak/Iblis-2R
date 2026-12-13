// Same logic as ICU's _isRegionSubtag: two ASCII letters or three ASCII digits; a negative length means NUL-terminated.
extern "C" unsigned long long strlen(const char* szText);
#pragma intrinsic(strlen)

inline unsigned char IsAsciiLetter_141436830(char c)
{
    return (unsigned char)(('a' <= c && c <= 'z') || ('A' <= c && c <= 'Z'));
}

inline bool IsAlphaString_141436830(const char* s, int nLength)
{
    for (int i = 0; i < nLength; i++)
    {
        if (!IsAsciiLetter_141436830(s[i]))
            return false;
    }
    return true;
}

inline bool IsNumericString_141436830(const char* s, int nLength)
{
    for (int i = 0; i < nLength; i++)
    {
        char c = s[i];
        if (!(c >= '0' && c <= '9'))
            return false;
    }
    return true;
}

// 0x0000000141436830
bool sub_0000000141436830(const char* s, int nLength)
{
    if (nLength < 0)
        nLength = (int)strlen(s);
    if (nLength == 2 && IsAlphaString_141436830(s, nLength))
        return true;
    if (nLength == 3 && IsNumericString_141436830(s, nLength))
        return true;
    return false;
}
