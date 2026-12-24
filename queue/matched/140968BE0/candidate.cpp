typedef unsigned char FT_Byte;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef char FT_String;

// FreeType FT_Service_PsCMapsRec (svpscmap.h), only adobe_std_strings
struct FT_Service_PsCMapsRec_FT
{
    void* pad_0[5];
    const char* (*adobe_std_strings)(FT_UInt string_index);   // 0x28
};
typedef const FT_Service_PsCMapsRec_FT* FT_Service_PsCMaps;

// FreeType CFF_FontRec (only the fields used here)
struct CFF_FontRec_FT
{
    FT_Byte pad_0[0x4D8];
    FT_UShort* charset_sids;                // 0x4D8 charset.sids
    FT_Byte pad_4E0[0x5C0 - 0x4E0];
    FT_UInt num_strings;                    // 0x5C0
    FT_Byte pad_5C4[0x4];
    FT_Byte** strings;                      // 0x5C8
    FT_Byte pad_5D0[0x10E0 - 0x5D0];
    FT_Service_PsCMaps psnames;             // 0x10E0
};
typedef CFF_FontRec_FT* CFF_Font;

// FreeType TT_FaceRec (only extra.data)
struct TT_FaceRec_FT
{
    FT_Byte pad_0[0x3A8];
    void* extra_data;                       // 0x3A8 extra.data
};
typedef TT_FaceRec_FT* TT_Face;

// FreeType cff_index_get_string (cffload.c)
static __forceinline FT_String* cff_index_get_string(CFF_Font font, FT_UInt element)
{
    return (element < font->num_strings) ? (FT_String*)font->strings[element] : 0;
}

// FreeType cff_index_get_sid_string (cffload.c)
static __forceinline FT_String* cff_index_get_sid_string(CFF_Font font, FT_UInt sid)
{
    /* value 0xFFFFU indicates a missing dictionary entry */
    if (sid == 0xFFFFU)
        return 0;

    /* if it is not a standard string, return it */
    if (sid > 390)
        return cff_index_get_string(font, sid - 391);

    /* CID-keyed CFF fonts don't have glyph names */
    if (!font->psnames)
        return 0;

    /* this is a standard string */
    return (FT_String*)font->psnames->adobe_std_strings(sid);
}

// FreeType cff_sid_to_glyph_name (cffcmap.c)
// 0x0000000140968BE0
const char* sub_0000000140968BE0(TT_Face face, FT_UInt idx)
{
    CFF_Font cff = (CFF_Font)face->extra_data;
    FT_UShort* sids = cff->charset_sids;
    FT_UInt sid = sids[idx];

    return cff_index_get_sid_string(cff, sid);
}
