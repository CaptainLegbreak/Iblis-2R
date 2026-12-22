extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)

inline bool IsSpace_140B4B3A0(char c)
{
    return c == ' ' || (unsigned char)(c - '\t') <= 4;
}

inline int ToLower_140B4B3A0(int c)
{
    return (unsigned char)(c - 'A') <= 25 ? c + 32 : c;
}

struct Result_140B4AF50;
unsigned char sub_0000000140B4AF50(const char* pText, const char* pEnd, bool bBrace, Result_140B4AF50* pResult);   // 0x0000000140B4AF50

// Recognises a "z" prefix, optionally followed by ':' and '{' (whitespace allowed between them); with the colon the
// rest goes to 0x140B4AF50. Returns 3 when the text does not start that way, 0 for a bare "z".
// 0x0000000140B4B3A0
unsigned char sub_0000000140B4B3A0(const char* pText, const char* pEnd, Result_140B4AF50* pResult)
{
    if (!pEnd)
        pEnd = pText + strlen(pText);
    bool bColon = false;
    bool bBrace = false;
    while (pText < pEnd && IsSpace_140B4B3A0(*pText))
        ++pText;
    if (pText >= pEnd)
        return 3;
    const char c = *pText++;
    while (pText < pEnd && IsSpace_140B4B3A0(*pText))
        ++pText;
    if (pText < pEnd)
    {
        if (*pText != ':')
            return 3;
        ++pText;
        bColon = true;
        while (pText < pEnd && IsSpace_140B4B3A0(*pText))
            ++pText;
        if (pText < pEnd && *pText == '{')
        {
            ++pText;
            bBrace = bColon;
            while (pText < pEnd && IsSpace_140B4B3A0(*pText))
                ++pText;
            if (pText >= pEnd)
                return 3;
        }
    }
    if (ToLower_140B4B3A0(c) != 'z')
        return 3;
    if (!bColon)
        return 0;
    return sub_0000000140B4AF50(pText, pEnd, bBrace, pResult);
}
