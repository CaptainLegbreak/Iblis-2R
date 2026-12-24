typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef char FT_Char;
typedef char FT_String;
typedef unsigned short FT_UShort;
typedef int FT_Int;
typedef unsigned int FT_UInt;
typedef long FT_Fixed;
typedef int FT_Error;

// FreeType FT_Service_PsCMapsRec (svpscmap.h), up to macintosh_name
struct FT_Service_PsCMapsRec_FT
{
    void* unicode_value;                    // 0x00
    void* unicodes_init;                    // 0x08
    void* unicodes_char_index;              // 0x10
    void* unicodes_char_next;               // 0x18
    const char* (*macintosh_name)(FT_UInt name_index);   // 0x20
};
typedef const FT_Service_PsCMapsRec_FT* FT_Service_PsCMaps;

// FreeType TT_Post_20Rec / TT_Post_25Rec / TT_Post_NamesRec (tttypes.h)
struct TT_Post_20Rec_FT
{
    FT_UShort num_glyphs;                   // 0x00
    FT_UShort num_names;                    // 0x02
    FT_UShort* glyph_indices;               // 0x08
    FT_Char** glyph_names;                  // 0x10
};
typedef TT_Post_20Rec_FT* TT_Post_20;
struct TT_Post_25Rec_FT
{
    FT_UShort num_glyphs;                   // 0x00
    FT_Char* offsets;                       // 0x08
};
typedef TT_Post_25Rec_FT* TT_Post_25;
struct TT_Post_NamesRec_FT
{
    FT_Bool loaded;                         // 0x00
    union
    {
        TT_Post_20Rec_FT format_20;
        TT_Post_25Rec_FT format_25;
    } names;                                // 0x08
};
typedef TT_Post_NamesRec_FT* TT_Post_Names;

// FreeType TT_FaceRec, the fields used here
struct TT_FaceRec_FT
{
    FT_Byte pad_0[0x174];
    FT_UShort numGlyphs;                    // 0x174 max_profile.numGlyphs
    FT_Byte pad_176[0x270 - 0x176];
    FT_Fixed FormatType;                    // 0x270 postscript.FormatType
    FT_Byte pad_274[0x2D8 - 0x274];
    void* psnames;                          // 0x2D8
    FT_Byte pad_2E0[0x350 - 0x2E0];
    TT_Post_NamesRec_FT postscript_names;   // 0x350
};
typedef TT_FaceRec_FT* TT_Face;

// FreeType load_post_names (ttpost.c)
FT_Error sub_000000014097B6C0(TT_Face face);   // 0x000000014097B6C0

#define MAC_NAME(x) (FT_String*)psnames->macintosh_name((FT_UInt)(x))

// FreeType tt_face_get_ps_name (ttpost.c)
// 0x000000014097B9F0
FT_Error sub_000000014097B9F0(TT_Face face, FT_UInt idx, FT_String** PSname)
{
    FT_Error error;
    TT_Post_Names names;
    FT_Fixed format;

    FT_Service_PsCMaps psnames;

    if (!face)
        return 0x23; /* Invalid_Face_Handle */

    if (idx >= (FT_UInt)face->numGlyphs)
        return 0x10; /* Invalid_Glyph_Index */

    psnames = (FT_Service_PsCMaps)face->psnames;
    if (!psnames)
        return 7; /* Unimplemented_Feature */

    names = &face->postscript_names;

    /* `.notdef' by default */
    *PSname = MAC_NAME(0);

    format = face->FormatType;

    if (format == 0x00010000L)
    {
        if (idx < 258) /* paranoid checking */
            *PSname = MAC_NAME(idx);
    }
    else if (format == 0x00020000L)
    {
        TT_Post_20 table = &names->names.format_20;

        if (!names->loaded)
        {
            error = sub_000000014097B6C0(face);
            if (error)
                goto End;
        }

        if (idx < (FT_UInt)table->num_glyphs)
        {
            FT_UShort name_index = table->glyph_indices[idx];

            if (name_index < 258)
                *PSname = MAC_NAME(name_index);
            else
                *PSname = (FT_String*)table->glyph_names[name_index - 258];
        }
    }
    else if (format == 0x00025000L)
    {
        TT_Post_25 table = &names->names.format_25;

        if (!names->loaded)
        {
            error = sub_000000014097B6C0(face);
            if (error)
                goto End;
        }

        if (idx < (FT_UInt)table->num_glyphs) /* paranoid checking */
            *PSname = MAC_NAME((FT_Int)idx + table->offsets[idx]);
    }

    /* nothing to do for format == 0x00030000L */

End:
    return 0;
}
