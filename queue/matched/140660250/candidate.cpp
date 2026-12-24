struct UI{char prefix[0xB9];bool textEnabled;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
extern float g_0000000141DEF328; // 0x0000000141DEF328
struct FontStyle;
extern FontStyle g_0000000141999DD0; // 0x0000000141999DD0
inline bool Enabled(){auto ui=g_0000000141E076A8;if(ui)return ui->textEnabled;return g_0000000141DEF328>0.f;}

// The two words of a font style this function reads: the font and its point size.
struct FontStyleHead_140660250
{
    int nFont;                          // 0x00
    unsigned int nPointSize;            // 0x04
};

struct FontMetrics_140660250
{
    char pad00[0x2C];
    int nLineHeight;                    // 0x2C  26.6 fixed point
};

struct FontFace_140660250
{
    char pad00[0x80];
    FontMetrics_140660250* pMetrics;    // 0x80
};

struct FontSlot_140660250
{
    FontFace_140660250* pFace;          // 0x00
    char pad08[0x10];
};
extern FontSlot_140660250 g_0000000141E07DE0[];   // 0x0000000141E07DE0

struct LegacyFont_140660250
{
    char pad00[0x0A];
    unsigned char nHeight;              // 0x0A
};
struct LegacyFontSlot_140660250
{
    LegacyFont_140660250* pFont;        // 0x00
    char pad08[0x20];
};
extern LegacyFontSlot_140660250 g_0000000141D39DF0[];   // 0x0000000141D39DF0
extern int g_0000000141ACC148; // 0x0000000141ACC148

int sub_0000000140660E70(int nFont);   // 0x0000000140660E70
void sub_0000000140965840(void* pFace, unsigned int nWidth, unsigned int nHeight);   // 0x0000000140965840

// Line height of the style's font in pixels (the default style when none is given), or the legacy font's height.
// 0x0000000140660250
int sub_0000000140660250(FontStyle* pStyle)
{
    if (Enabled())
    {
        const FontStyleHead_140660250* pHead = (const FontStyleHead_140660250*)(pStyle ? pStyle : &g_0000000141999DD0);
        unsigned int nPointSize = pHead->nPointSize;
        FontFace_140660250* pFace = g_0000000141E07DE0[sub_0000000140660E70(pHead->nFont)].pFace;
        unsigned int nPixels = (unsigned int)((float)nPointSize * 100.0f / 72.0f + 0.5f);
        sub_0000000140965840(pFace, nPixels, nPixels);
        return pFace->pMetrics->nLineHeight >> 6;
    }
    return g_0000000141D39DF0[g_0000000141ACC148].pFont->nHeight;
}
