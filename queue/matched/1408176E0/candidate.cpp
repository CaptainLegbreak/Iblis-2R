#include <string.h>
// The body is here because the compiler of the original knew it.
// 0x0000000140806260
static __declspec(noinline) void sub_0000000140806260(unsigned int* pFlags, void* p2, ...)
{
    *pFlags |= 0x20003;
}
extern const unsigned short g_0000000141DE7530[256];   // 0x0000000141DE7530
extern const signed char g_0000000141EFC000[256];   // 0x0000000141EFC000

#define PARSE_ERROR(...) sub_0000000140806260(pErrors, (void*)__VA_ARGS__)

inline bool IsPlainStart(unsigned char c)
{
    return (g_0000000141DE7530[c] & 0x880) || c == '#' || c == '$' || c == '%' || c == '\'' || c == '*' || c == '+' || c == '.' || c == '/' || c == ':' || c == '<' || c == '>' || c == '?' || c == '@' || c == '[' || c == '\\' || c == ']' || c == '^' || c == '~';
}

inline bool IsPlainEnd(unsigned char c)
{
    return c == ';' || c == ',' || c == '}' || (g_0000000141DE7530[c] & 0x40);
}

// Reads hexadecimal digits up to pEnd. Returns where it stopped, or null when there is no text.
inline const char* ParseHex(const char* pText, const char* pEnd, unsigned int* pValue)
{
    unsigned int nValue = 0;
    *pValue = 0;
    if (pText >= pEnd)
        return nullptr;
    {
        do
        {
            unsigned int nDigit = g_0000000141EFC000[(unsigned char)*pText];
            if (nDigit > 15)
                break;
            nValue = (nValue << 4) + nDigit;
            ++pText;
        } while (pText < pEnd);
    }
    *pValue = nValue;
    return pText;
}

inline void SyntaxError(unsigned int* pErrors, const char* pText, int nPosition, const char* szWhere)
{
    char c = pText[nPosition - 1];
    if (!c)
        PARSE_ERROR("parse error (c%d): unexpected end of file", nPosition);
    else if (g_0000000141DE7530[(unsigned char)c] & 0x10)
        PARSE_ERROR("syntax error (c%d): invalid character%s: '%c'", nPosition, szWhere, c);
    else
        PARSE_ERROR("syntax error (c%d): invalid character%s: (ASCII %d)", nPosition, szWhere, c);
}

// Parses a block link ("null", or '$' and an object's UID in hexadecimal, plain or quoted). Returns the number of
// characters read, 0 on an error.
// 0x00000001408176E0
unsigned int sub_00000001408176E0_ParseLink(const char* pText, unsigned int nLength, void*, unsigned int* pUid, unsigned int* pErrors)
{
    char szNull[] = "null";
    if (nLength >= 4 && !strncmp(pText, szNull, 4))
        return 4;

    unsigned int i = *pText == '"';
    if (i == nLength || pText[i] != '$')
    {
        PARSE_ERROR("Link parse error: expecting '$'");
        return 0;
    }
    ++i;

    unsigned int nStart = i;
    if (*pText == '"')
    {
        while (i < nLength && pText[i] != '"')
            ++i;
    }
    else
    {
        if (i == nLength || !IsPlainStart(pText[i]))
        {
            SyntaxError(pErrors, pText, 0, " for a block link");
            return 0;
        }
        while (i < nLength && !IsPlainEnd(pText[i]))
            ++i;
    }

    const char* pEnd = pText + i;
    unsigned int nUid;
    if (ParseHex(pText + nStart, pEnd, &nUid) != pEnd)
    {
        PARSE_ERROR("Link parse error: ill-formed UID");
        return 0;
    }
    if (nUid == 0 || nUid == 0xFFFFFFFF)
    {
        PARSE_ERROR("Link parse error: %08X is not a valid object UID", nUid);
        return 0;
    }
    if (*pText == '"')
    {
        if (i == nLength || *pEnd != '"')
        {
            PARSE_ERROR("Link parse error: mismatching quote: \"");
            return 0;
        }
        ++i;
    }
    *pUid = nUid;
    return i;
}
