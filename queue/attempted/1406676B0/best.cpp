// The glyph of the current font for a character: a binary search by character code, with glyph 31 where the character
// has no glyph or takes two UTF-16 units.
struct FontHeader_1406676B0
{
    char _unk0x00[8];
    unsigned short nGlyphs;                 // 0x08
};

struct Glyph_1406676B0
{
    unsigned short nChar;                   // 0x00
    char _unk0x02[12];
};

struct Font_1406676B0
{
    char _unk0x00[0x10];
    FontHeader_1406676B0* pHeader;          // 0x10
    Glyph_1406676B0* pGlyphs;               // 0x18
    char _unk0x20[8];
};

extern int g_0000000141ACC148;   // 0x0000000141ACC148
extern Font_1406676B0 g_0000000141D39DE0[4];   // 0x0000000141D39DE0
int sub_00000001406694A0(const unsigned int* pSource, unsigned long long nSource, unsigned short* pDest, unsigned long long nDest, unsigned long long* pnWritten, void* pError, unsigned int* pState);   // 0x00000001406694A0

// 0x00000001406676B0
Glyph_1406676B0* sub_00000001406676B0(unsigned int nCodePoint)
{
    Font_1406676B0* const pFont = &g_0000000141D39DE0[g_0000000141ACC148];
    unsigned int nState = 0;
    int nTries = 0;
    int nFirst = 0;
    int nLast = pFont->pHeader->nGlyphs - 1;
    unsigned short nChar;
    unsigned long long nWritten;
    if (sub_00000001406694A0(&nCodePoint, 1, &nChar, 1, &nWritten, nullptr, &nState) == 0 && nWritten == 1)
    {
        while (nLast >= nFirst)
        {
            ++nTries;
            const int nMiddle = (nLast + nFirst) / 2;
            if (pFont->pGlyphs[nMiddle].nChar == nChar)
                return &pFont->pGlyphs[nMiddle];
            if (nChar < pFont->pGlyphs[nMiddle].nChar)
                nLast = nMiddle - 1;
            else
                nFirst = nMiddle + 1;
            if (nTries > 1000)
                break;
        }
    }
    return &pFont->pGlyphs[31];
}
