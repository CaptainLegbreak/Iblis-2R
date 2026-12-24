extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)

inline bool IsSpace_140AD1440(char c)
{
    return c == ' ' || (unsigned char)(c - '\t') <= 4;
}

inline int ToLower_140AD1440(int c)
{
    return (unsigned char)(c - 'A') <= 25 ? c + 32 : c;
}

struct Result_140AD0FF0;
unsigned char sub_0000000140AD0FF0(const char* pText, const char* pEnd, bool bBrace, Result_140AD0FF0* pResult);   // 0x0000000140AD0FF0

// Recognises a "z" prefix, optionally followed by ':' and '{' (whitespace allowed between them); with the colon the
// rest goes to 0x140AD0FF0. Returns 3 when the text does not start that way, 0 for a bare "z".
// 0x0000000140AD1440
unsigned char sub_0000000140AD1440(const char* pText, const char* pEnd, Result_140AD0FF0* pResult)
{
    if (!pEnd)
        pEnd = pText + strlen(pText);
    bool bColon = false;
    bool bBrace = false;
    while (pText < pEnd && IsSpace_140AD1440(*pText))
        ++pText;
    if (pText >= pEnd)
        return 3;
    const char c = *pText++;
    while (pText < pEnd && IsSpace_140AD1440(*pText))
        ++pText;
    if (pText < pEnd)
    {
        if (*pText != ':')
            return 3;
        ++pText;
        bColon = true;
        while (pText < pEnd && IsSpace_140AD1440(*pText))
            ++pText;
        if (pText < pEnd && *pText == '{')
        {
            ++pText;
            bBrace = bColon;
            while (pText < pEnd && IsSpace_140AD1440(*pText))
                ++pText;
            if (pText >= pEnd)
                return 3;
        }
    }
    if (ToLower_140AD1440(c) != 'z')
        return 3;
    if (!bColon)
        return 0;
    return sub_0000000140AD0FF0(pText, pEnd, bBrace, pResult);
}
