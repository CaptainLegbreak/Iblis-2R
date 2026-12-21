typedef unsigned char FT_Byte;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef int FT_Error;

// FreeType CFF_FontRec (only the fields used here)
struct CFF_FontRec_FT
{
    FT_Byte pad_0[0x20];
    FT_UInt num_glyphs;                     // 0x20
    FT_Byte pad_24[0x4D8 - 0x24];
    FT_UShort* charset_sids;                // 0x4D8 charset.sids
    FT_Byte pad_4E0[0x664 - 0x4E0];
    FT_UInt cid_registry;                   // 0x664 top_font.font_dict.cid_registry
};
typedef CFF_FontRec_FT* CFF_Font;

// FreeType CFF_FaceRec / TT_FaceRec (only extra.data)
struct CFF_FaceRec_FT
{
    FT_Byte pad_0[0x3A8];
    void* extra_data;                       // 0x3A8 extra.data
};
typedef CFF_FaceRec_FT* CFF_Face;

// FreeType cff_get_cid_from_glyph_index (cffdrivr.c)
// 0x00000001409DC6B0
FT_Error sub_00000001409DC6B0(CFF_Face face, FT_UInt glyph_index, FT_UInt* cid)
{
    FT_Error error = 0;
    CFF_Font cff;

    cff = (CFF_Font)face->extra_data;

    if (cff)
    {
        FT_UInt c;

        if (cff->cid_registry == 0xFFFFU)
        {
            error = 6;
            goto Fail;
        }

        if (glyph_index > cff->num_glyphs)
        {
            error = 6;
            goto Fail;
        }

        c = cff->charset_sids[glyph_index];

        if (cid)
            *cid = c;
    }

Fail:
    return error;
}
