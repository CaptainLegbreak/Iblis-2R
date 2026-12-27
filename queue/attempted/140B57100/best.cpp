// The value that a sequence's lead and continuation markers add up to, by the sequence's length.
static const unsigned int g_00000001415C6340[7] =     // 0x00000001415C6340
{
    0x00000000, 0x00000000, 0x00003080, 0x000E2080, 0x03C82080, 0xFA082080, 0x82082080
};
extern const unsigned char g_00000001415C6360[256];   // 0x00000001415C6360

// Decodes the next UTF-8 sequence and moves the source past it. pCode receives the code point (U+FFFD outside the
// basic plane) and pUpper its upper-case form for ASCII, Latin and Cyrillic letters. Returns the sequence's length,
// or 0 when the string ends inside it.
// 0x0000000140B57100
int sub_0000000140B57100(const unsigned char** ppSource, unsigned int* pCode, unsigned int* pUpper)
{
    *pUpper = 0;

    const unsigned char* pSource = *ppSource;
    unsigned char ch = *pSource;
    unsigned int nCode;
    const unsigned char nLength = g_00000001415C6360[ch];
    *pCode = 0;

    switch (nLength)
    {
    case 6:
        nCode = *pCode;
        *ppSource = ++pSource;
        *pCode = nCode + ch;
        if (!*pSource)
            return 0;
        ch = *pSource;
        *pCode <<= 6;
    case 5:
        nCode = *pCode;
        *ppSource = ++pSource;
        *pCode = nCode + ch;
        if (!*pSource)
            return 0;
        ch = *pSource;
        *pCode <<= 6;
    case 4:
        nCode = *pCode;
        *ppSource = ++pSource;
        *pCode = nCode + ch;
        if (!*pSource)
            return 0;
        ch = *pSource;
        *pCode <<= 6;
    case 3:
        nCode = *pCode;
        *ppSource = ++pSource;
        *pCode = nCode + ch;
        if (!*pSource)
            return 0;
        ch = *pSource;
        *pCode <<= 6;
    case 2:
        nCode = *pCode;
        *ppSource = ++pSource;
        *pCode = nCode + ch;
        if (!*pSource)
            return 0;
        ch = *pSource;
        *pCode <<= 6;
    case 1:
        nCode = *pCode;
        *ppSource = ++pSource;
        *pCode = nCode + ch;
    }

    *pCode -= g_00000001415C6340[nLength];
    if (*pCode > 0xFFFF)
        *pCode = 0xFFFD;

    nCode = *pCode;
    switch (nLength)
    {
    case 1:
        if (nCode >= 'a' && nCode <= 'z')
            nCode -= 0x20;
        break;
    case 2:
        if (nCode >= 0xE0 && nCode <= 0xFE)
            nCode -= 0x20;
        else if (nCode == 0x153)
            nCode = 0x152;
        else if (nCode == 0x451)
            nCode = 0x401;
        else if (nCode >= 0x430 && nCode <= 0x44F)
            nCode -= 0x20;
        break;
    }
    *pUpper = nCode;
    return nLength;
}
