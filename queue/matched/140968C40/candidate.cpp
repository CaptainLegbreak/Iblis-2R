typedef unsigned char FT_Byte;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef int FT_Error;
typedef void* FT_Pointer;
struct FT_MemoryRec_;
typedef FT_MemoryRec_* FT_Memory;
struct PS_UnicodesRec_;
typedef PS_UnicodesRec_* PS_Unicodes;

// FreeType TT_FaceRec (only memory and extra.data)
struct TT_FaceRec_FT
{
    FT_Byte pad_0[0x98];
    FT_Memory memory;                       // 0x98
    FT_Byte pad_A0[0x3A8 - 0xA0];
    void* extra_data;                       // 0x3A8 extra.data
};
typedef TT_FaceRec_FT* TT_Face;

typedef const char* (*PS_GetGlyphNameFunc)(FT_Pointer data, FT_UInt string_index);
typedef void (*PS_FreeGlyphNameFunc)(FT_Pointer data, const char* name);

// FreeType FT_Service_PsCMapsRec (svpscmap.h)
struct FT_Service_PsCMapsRec_FT
{
    void* unicode_value;                    // 0x00
    FT_Error (*unicodes_init)(FT_Memory memory, PS_Unicodes unicodes, FT_UInt num_glyphs,
                              PS_GetGlyphNameFunc get_glyph_name, PS_FreeGlyphNameFunc free_glyph_name,
                              FT_Pointer glyph_data);   // 0x08
};
typedef const FT_Service_PsCMapsRec_FT* FT_Service_PsCMaps;

// FreeType CFF_FontRec (only the fields used here)
struct CFF_FontRec_FT
{
    FT_Byte pad_0[0x20];
    FT_UInt num_glyphs;                     // 0x20
    FT_Byte pad_24[0x4D8 - 0x24];
    FT_UShort* charset_sids;                // 0x4D8 charset.sids
    FT_Byte pad_4E0[0x10E0 - 0x4E0];
    FT_Service_PsCMaps psnames;             // 0x10E0
};
typedef CFF_FontRec_FT* CFF_Font;

// FreeType FT_CMapRec: charmap.face first
struct PS_UnicodesRec_
{
    TT_Face face;                           // 0x00 cmap.charmap.face
};

// FreeType cff_sid_to_glyph_name (cffcmap.c)
const char* sub_0000000140968BE0(TT_Face face, FT_UInt idx);   // 0x0000000140968BE0

// FreeType cff_cmap_unicode_init (cffcmap.c)
// 0x0000000140968C40
FT_Error sub_0000000140968C40(PS_Unicodes unicodes, FT_Pointer pointer)
{
    TT_Face face = unicodes->face;
    FT_Memory memory = face->memory;
    CFF_Font cff = (CFF_Font)face->extra_data;
    FT_UShort* sids = cff->charset_sids;
    FT_Service_PsCMaps psnames = cff->psnames;

    (void)pointer;

    /* can't build Unicode map for CID-keyed font */
    /* because we don't know glyph names.        */
    if (!sids)
        return 0xA3; /* No_Unicode_Glyph_Name */

    return psnames->unicodes_init(memory,
                                  unicodes,
                                  cff->num_glyphs,
                                  (PS_GetGlyphNameFunc)&sub_0000000140968BE0,
                                  (PS_FreeGlyphNameFunc)0,
                                  (FT_Pointer)face);
}
