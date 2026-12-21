typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef char FT_String;
typedef unsigned short FT_UShort;
typedef int FT_Int;
typedef unsigned int FT_UInt;
typedef unsigned long FT_ULong;
typedef int FT_Error;
#include "/home/claude/scripts/ft/ftmodule.h"

struct CFF_FaceRec_GN_FT;
// FreeType FT_Service_GlyphDictRec, up to get_name
struct FT_Service_GlyphDictRec_FT
{
    FT_Error (*get_name)(CFF_FaceRec_GN_FT* face, FT_UInt glyph_index, FT_Pointer buffer, FT_UInt buffer_max);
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
struct CFF_FontRec_GN_FT
{
    char unk0x0000[0x24];
    FT_Byte version_major;                  // 0x0024
    char unk0x0025[0x4D8 - 0x25];
    FT_UShort* charset_sids;                // 0x04D8 (charset.sids)
    char unk0x04E0[0x5C0 - 0x4E0];
    FT_UInt num_strings;                    // 0x05C0
    FT_Byte** strings;                      // 0x05C8
    char unk0x05D0[0x10E0 - 0x5D0];
    FT_Service_PsCMapsRec_FT* psnames;      // 0x10E0
};
typedef CFF_FontRec_GN_FT* CFF_Font;
// FreeType CFF_FaceRec (a TT_FaceRec), only what this function uses
struct CFF_FaceRec_GN_FT
{
    char unk0x000[0x90];
    FT_ModuleRec_FT* driver;                // 0x090 (root.driver)
    char unk0x098[0x3A8 - 0x98];
    CFF_Font extra_data;                    // 0x3A8 (extra.data)
};
typedef CFF_FaceRec_GN_FT* CFF_Face;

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
// FreeType ft_mem_strcpyn (ftutil.c)
static inline FT_Int ft_mem_strcpyn(char* dst, const char* src, FT_ULong size)
{
    while (size > 1 && *src != 0)
    {
        *dst++ = *src++;
        size--;
    }

    *dst = 0;

    return *src != 0;
}
#define FT_STRCPYN(dst, src, size) ft_mem_strcpyn((char*)dst, (const char*)(src), (FT_ULong)(size))

// FreeType cff_get_glyph_name (cffdrivr.c)
// 0x00000001409DBBA0
FT_Error sub_00000001409DBBA0(CFF_Face face, FT_UInt glyph_index, FT_Pointer buffer, FT_UInt buffer_max)
{
    CFF_Font font = face->extra_data;
    FT_String* gname;
    FT_UShort sid;
    FT_Error error;

    if (font->version_major == 2)
    {
        FT_Library library = face->driver->library;
        FT_Module sfnt_module = FT_Get_Module(library, "sfnt");
        FT_Service_GlyphDictRec_FT* service =
            (FT_Service_GlyphDictRec_FT*)ft_module_get_service(sfnt_module, "glyph-dict", 0);

        if (service && service->get_name)
            return service->get_name(face, glyph_index, buffer, buffer_max);
        else
        {
            error = 0xB;
            goto Exit;
        }
    }

    if (!font->psnames)
    {
        error = 0xB;
        goto Exit;
    }

    sid = font->charset_sids[glyph_index];

    gname = cff_index_get_sid_string(font, sid);

    if (gname)
        FT_STRCPYN(buffer, gname, buffer_max);

    error = 0;

Exit:
    return error;
}
