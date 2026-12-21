extern "C" char* __cdecl strstr(const char* pText, const char* pFind);
typedef unsigned char FT_Byte;
typedef char FT_String;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef int FT_Error;
#include "/home/claude/scripts/ft/ftmem.h"
#include "/home/claude/scripts/ft/ftalloc.h"

// FreeType PS_FontExtraRec
struct PS_FontExtraRec_FT
{
    FT_UShort fs_type;                      // 0x00
};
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
// FreeType CFF_FontRec, only what this function uses
struct CFF_FontRec_Extra_FT
{
    char unk0x0000[0x5C0];
    FT_UInt num_strings;                    // 0x05C0
    FT_Byte** strings;                      // 0x05C8
    char unk0x05D0[0x660 - 0x5D0];
    FT_UInt embedded_postscript;            // 0x0660 (top_font.font_dict.embedded_postscript)
    char unk0x0664[0x10E0 - 0x664];
    FT_Service_PsCMapsRec_FT* psnames;      // 0x10E0
    char unk0x10E8[0x1138 - 0x10E8];
    PS_FontExtraRec_FT* font_extra;         // 0x1138
};
typedef CFF_FontRec_Extra_FT* CFF_Font;
// FreeType CFF_FaceRec (a TT_FaceRec), only what this function uses
struct CFF_FaceRec_Extra_FT
{
    char unk0x000[0x98];
    FT_Memory memory;                       // 0x098 (root.memory)
    char unk0x0A0[0x3A8 - 0xA0];
    CFF_Font extra_data;                    // 0x3A8 (extra.data)
};
typedef CFF_FaceRec_Extra_FT* CFF_Face;

// FreeType cff_index_get_string / cff_index_get_sid_string (cffload.c)
static inline FT_String* cff_index_get_string(CFF_Font font, FT_UInt element)
{
    return (element < font->num_strings) ? (FT_String*)font->strings[element] : 0;
}
static inline FT_String* cff_index_get_sid_string(CFF_Font font, FT_UInt sid)
{
    if (sid == 0xFFFFU)
        return 0;

    if (sid > 390)
        return cff_index_get_string(font, sid - 391);

    if (!font->psnames)
        return 0;

    return (FT_String*)font->psnames->adobe_std_strings(sid);
}

// FreeType cff_ps_get_font_extra (cffdrivr.c)
// 0x00000001409DC1B0
FT_Error sub_00000001409DC1B0(CFF_Face face, PS_FontExtraRec_FT* afont_extra)
{
    CFF_Font cff = (CFF_Font)face->extra_data;
    FT_Error error = 0;

    if (cff && cff->font_extra == 0)
    {
        PS_FontExtraRec_FT* font_extra = 0;
        FT_Memory memory = face->memory;
        FT_String* embedded_postscript;

        if (FT_ALLOC(font_extra, sizeof(*font_extra)))
            goto Fail;

        font_extra->fs_type = 0U;

        embedded_postscript = cff_index_get_sid_string(cff, cff->embedded_postscript);
        if (embedded_postscript)
        {
            FT_String* start_fstype;
            FT_String* start_def;

            if ((start_fstype = strstr(embedded_postscript, "/FSType")) != 0 &&
                (start_def = strstr(start_fstype + sizeof("/FSType") - 1, "def")) != 0)
            {
                FT_String* s;

                for (s = start_fstype + sizeof("/FSType") - 1; s != start_def; s++)
                {
                    if (*s >= '0' && *s <= '9')
                    {
                        if (font_extra->fs_type >= (0xFFFF - 9) / 10)
                        {
                            font_extra->fs_type = 0U;
                            break;
                        }

                        font_extra->fs_type *= 10;
                        font_extra->fs_type += (FT_UShort)(*s - '0');
                    }
                    else if (*s != ' ' && *s != '\n' && *s != '\r')
                    {
                        font_extra->fs_type = 0U;
                        break;
                    }
                }
            }
        }

        cff->font_extra = font_extra;
    }

    if (cff)
        *afont_extra = *cff->font_extra;

Fail:
    return error;
}
