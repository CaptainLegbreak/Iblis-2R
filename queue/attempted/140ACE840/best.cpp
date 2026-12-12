struct Font_140ACE840
{
    unsigned char pad0[0x14];       // 0x00
    unsigned short nFirstGlyph;     // 0x14
    unsigned short nLastGlyph;      // 0x16
    unsigned char pad18[0x18];      // 0x18
    unsigned short* pGlyphFlags;    // 0x30
};

unsigned short sub_0000000140ACE010(Font_140ACE840* pFont);   // 0x0000000140ACE010

struct Reader_140ACE840
{
    void* pVtbl;                    // 0x00
    Font_140ACE840* pFont;          // 0x08
};

// Reads the next glyph id and returns the byte before it when the glyph is flagged.
// 0x0000000140ACE840
unsigned char sub_0000000140ACE840(Reader_140ACE840* pReader)
{
    Font_140ACE840* pFont = pReader->pFont;
    const unsigned short nId = sub_0000000140ACE010(pFont);
    if (nId >= 0xFE00)
        return (unsigned char)nId;
    if (nId < pFont->nFirstGlyph || nId >= pFont->nLastGlyph)
        return 0;
    if (!(pFont->pGlyphFlags[nId] & 0x80))
        return 0;
    return (unsigned char)pFont->pGlyphFlags[nId - 1];
}
