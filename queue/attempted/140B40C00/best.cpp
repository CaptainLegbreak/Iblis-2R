// Compares a name in a path expression with the bytes of a label, letter case aside when the matcher says so. '#' turns
// two-digit hexadecimal on and off; '/' and ':' end the name. Returns how many bytes agreed; 0 for a bad digit.
struct Matcher_140B40C00
{
    char unk0x00[0x24];
    unsigned int nFlags;                    // 0x24
};
static __forceinline bool IsHex(char c)
{
    return (unsigned char)(c - '0') <= 9 || (unsigned char)(c - 'a') <= 5 || (unsigned char)(c - 'A') <= 5;
}
static __forceinline unsigned char HexValue(int c)
{
    if ((unsigned int)(c - '0') <= 9)
        return (unsigned char)(c - '0');
    if ((unsigned int)(c - 'a') <= 5)
        return (unsigned char)(c - 'a' + 10);
    if ((unsigned int)(c - 'A') <= 5)
        return (unsigned char)(c - 'A' + 10);
    return 0;
}

// 0x0000000140B40C00
unsigned char sub_0000000140B40C00(const Matcher_140B40C00* pMatcher, const char** ppText, bool* pHex, const unsigned char* pLabel, unsigned char nLabel)
{
    const bool bIgnoreCase = (pMatcher->nFlags >> 3) & 1;
    const unsigned char* pByte = pLabel;
    const unsigned char* const pEnd = pLabel + nLabel;
    while (**ppText && pByte < pEnd)
    {
        char c = *(*ppText)++;
        if (c == '#')
        {
            c = *(*ppText)++;
            *pHex = !*pHex;
            if (c == 0 || c == '/' || c == ':')
                break;
        }
        else if (!*pHex && (c == '/' || c == ':'))
        {
            break;
        }
        unsigned char nByte;
        if (*pHex)
        {
            const char cLow = **ppText;
            if (!IsHex(cLow))
                return 0;
            ++*ppText;
            nByte = (unsigned char)((HexValue(c) << 4) + HexValue(cLow));
        }
        else if (bIgnoreCase && (unsigned char)(c - 'A') <= 25)
        {
            nByte = (unsigned char)(c + 0x20);
        }
        else
        {
            nByte = (unsigned char)c;
        }
        if (nByte != *pByte)
            break;
        ++pByte;
    }
    if (*pHex && **ppText == '#')
    {
        ++*ppText;
        *pHex = false;
    }
    return (unsigned char)(pByte - pLabel);
}
