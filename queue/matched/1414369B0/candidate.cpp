typedef unsigned long long size_t;
extern "C" size_t strlen(const char* pString);
#pragma intrinsic(strlen)

inline bool IsAsciiAlpha_1414369B0(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

inline char ToAsciiLower_1414369B0(char c)
{
    return (c >= 'A' && c <= 'Z') ? (char)(c + ('a' - 'A')) : c;
}

// True when the text is a single ASCII letter other than x or X.
// 0x00000001414369B0
bool sub_00000001414369B0(const char* pText, int nLength)
{
    if (nLength < 0)
        nLength = (int)strlen(pText);
    if (nLength == 1 && IsAsciiAlpha_1414369B0(pText[0]) && ToAsciiLower_1414369B0(pText[0]) != 'x')
        return true;
    return false;
}
