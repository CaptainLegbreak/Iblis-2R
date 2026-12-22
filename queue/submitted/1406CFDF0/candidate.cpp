struct UI{char prefix[0xB9];bool textEnabled;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern float g_0000000141EDE590; // 0x0000000141EDE590
struct FontStyle;
extern FontStyle g_0000000141A88FD0; // 0x0000000141A88FD0
inline bool Enabled(){auto ui=g_0000000141EF6910;if(ui)return ui->textEnabled;return g_0000000141EDE590>0.f;}

// The two words of a font style this function reads: the font and its point size.
struct FontStyleHead_1406CFDF0
{
    int nFont;                          // 0x00
    unsigned int nPointSize;            // 0x04
};

struct FontMetrics_1406CFDF0
{
    char pad00[0x2C];
    int nLineHeight;                    // 0x2C  26.6 fixed point
};

struct FontFace_1406CFDF0
{
    char pad00[0x80];
    FontMetrics_1406CFDF0* pMetrics;    // 0x80
};

struct FontSlot_1406CFDF0
{
    FontFace_1406CFDF0* pFace;          // 0x00
    char pad08[0x10];
};
extern FontSlot_1406CFDF0 g_0000000141EF7050[];   // 0x0000000141EF7050

struct LegacyFont_1406CFDF0
{
    char pad00[0x0A];
    unsigned char nHeight;              // 0x0A
};
struct LegacyFontSlot_1406CFDF0
{
    LegacyFont_1406CFDF0* pFont;        // 0x00
    char pad08[0x20];
};
extern LegacyFontSlot_1406CFDF0 g_0000000141E29070[];   // 0x0000000141E29070
extern int g_00000001419F66FC; // 0x00000001419F66FC

int sub_00000001406D0A10(int nFont);   // 0x00000001406D0A10
void sub_00000001409D8450(void* pFace, unsigned int nWidth, unsigned int nHeight);   // 0x00000001409D8450

// Line height of the style's font in pixels (the default style when none is given), or the legacy font's height.
// 0x00000001406CFDF0
int sub_00000001406CFDF0(FontStyle* pStyle)
{
    if (Enabled())
    {
        const FontStyleHead_1406CFDF0* pHead = (const FontStyleHead_1406CFDF0*)(pStyle ? pStyle : &g_0000000141A88FD0);
        unsigned int nPointSize = pHead->nPointSize;
        FontFace_1406CFDF0* pFace = g_0000000141EF7050[sub_00000001406D0A10(pHead->nFont)].pFace;
        unsigned int nPixels = (unsigned int)((float)nPointSize * 100.0f / 72.0f + 0.5f);
        sub_00000001409D8450(pFace, nPixels, nPixels);
        return pFace->pMetrics->nLineHeight >> 6;
    }
    return g_0000000141E29070[g_00000001419F66FC].pFont->nHeight;
}
