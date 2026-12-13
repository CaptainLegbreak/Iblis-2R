struct FontData140ACEF40
{
    char pUnused00[0x38];
    unsigned char* pPages;
};
unsigned short sub_0000000140AE54B0(FontData140ACEF40* pData);   // 0x0000000140AE54B0
struct D2Font140ACEF40Strc
{
    void* pUnused00;
    FontData140ACEF40* pData;
};

// Whether a character can be drawn: below 0x300 always; otherwise it needs a glyph bit (above 0xFFFF it is not checked)
// or a font whose limit is at most 0xFF.
// 0x0000000140ACEF40
bool sub_0000000140ACEF40(D2Font140ACEF40Strc* pFont, int nChar)
{
    FontData140ACEF40* pData = pFont->pData;
    if (nChar < 0x300)
    {
        return true;
    }
    if (nChar <= 0xFFFF)
    {
        unsigned char nBits = pData->pPages[nChar >> 8];
        if (!nBits)
        {
            return true;
        }
        unsigned char bPresent = (unsigned char)(nBits >> ((unsigned char)(nChar >> 5) & 7)) & 1;
        if (!bPresent)
        {
            return true;
        }
    }
    if (sub_0000000140AE54B0(pData) > 0xFF)
    {
        return false;
    }
    return true;
}
