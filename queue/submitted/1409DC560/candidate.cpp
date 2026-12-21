typedef unsigned char FT_Byte;
typedef char FT_String;
typedef int FT_Int;
typedef unsigned int FT_UInt;
typedef long FT_Long;
typedef int FT_Error;

// FreeType FT_Service_PsCMapsRec, up to adobe_std_strings
struct FT_Service_PsCMapsRec_FT
{
    void* unicode_value;                    // 0x00
    void* unicodes_init;                    // 0x08
    void* unicodes_char_index;              // 0x10
    void* unicodes_char_next;               // 0x18
    void* macintosh_name;                   // 0x20
    const char* (*adobe_std_strings)(FT_UInt string_index);   // 0x28
};
// FreeType CFF_FontRecDictRec, only the CID ROS fields
struct CFF_FontRecDictRec_ROS_FT
{
    char unk0x00[0x84];
    FT_UInt cid_registry;                   // 0x84
    FT_UInt cid_ordering;                   // 0x88
    FT_Long cid_supplement;                 // 0x8C
};
// FreeType CFF_FontRec, only what this function uses
struct CFF_FontRec_ROS_FT
{
    char unk0x0000[0x5C0];
    FT_UInt num_strings;                    // 0x05C0
    FT_Byte** strings;                      // 0x05C8
    char unk0x05D0[0x5E0 - 0x5D0];
    CFF_FontRecDictRec_ROS_FT font_dict;    // 0x05E0 (top_font.font_dict)
    char unk0x0670[0x10E0 - 0x670];
    FT_Service_PsCMapsRec_FT* psnames;      // 0x10E0
    char unk0x10E8[0x10F8 - 0x10E8];
    const char* registry;                   // 0x10F8
    const char* ordering;                   // 0x1100
};
typedef CFF_FontRec_ROS_FT* CFF_Font;
// FreeType CFF_FaceRec (a TT_FaceRec), only extra.data
struct CFF_FaceRec_ROS_FT
{
    char unk0x000[0x3A8];
    CFF_Font extra_data;                    // 0x3A8 (extra.data)
};
typedef CFF_FaceRec_ROS_FT* CFF_Face;

// FreeType cff_index_get_string / cff_index_get_sid_string (cffload.c)
static __forceinline FT_String* cff_index_get_string(CFF_Font font, FT_UInt element)
{
    return (element < font->num_strings) ? (FT_String*)font->strings[element] : 0;
}
static __forceinline FT_String* cff_index_get_sid_string(CFF_Font font, FT_UInt sid)
{
    if (sid == 0xFFFFU)
        return 0;

    if (sid > 390)
        return cff_index_get_string(font, sid - 391);

    if (!font->psnames)
        return 0;

    return (FT_String*)font->psnames->adobe_std_strings(sid);
}

// FreeType cff_get_ros (cffdrivr.c)
// 0x00000001409DC560
FT_Error sub_00000001409DC560(CFF_Face face, const char** registry, const char** ordering, FT_Int* supplement)
{
    FT_Error error = 0;
    CFF_Font cff = face->extra_data;

    if (cff)
    {
        CFF_FontRecDictRec_ROS_FT* dict = &cff->font_dict;

        if (dict->cid_registry == 0xFFFFU)
        {
            error = 6;
            goto Fail;
        }

        if (registry)
        {
            if (!cff->registry)
                cff->registry = cff_index_get_sid_string(cff, dict->cid_registry);
            *registry = cff->registry;
        }

        if (ordering)
        {
            if (!cff->ordering)
                cff->ordering = cff_index_get_sid_string(cff, dict->cid_ordering);
            *ordering = cff->ordering;
        }

        if (supplement)
            *supplement = (FT_Int)dict->cid_supplement;
    }

Fail:
    return error;
}
