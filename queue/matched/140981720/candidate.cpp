typedef unsigned char FT_Byte;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef unsigned int FT_UInt32;
extern "C" int __cdecl strcmp(const char* psz1, const char* psz2);
#pragma intrinsic(strcmp)
#define ft_strcmp strcmp

typedef const char* (*PS_Adobe_Std_StringsFunc)(FT_UInt string_index);

// FreeType T1_CMapStdRec (t1cmap.h)
struct T1_CMapStdRec_FT
{
    FT_Byte cmap[0x18];                     // 0x00 FT_CMapRec
    const FT_UShort* code_to_sid;           // 0x18
    PS_Adobe_Std_StringsFunc sid_to_string; // 0x20
    FT_UInt num_glyphs;                     // 0x28
    const char* const* glyph_names;         // 0x30
};
typedef T1_CMapStdRec_FT* T1_CMapStd;

// FreeType t1_cmap_std_char_index (t1cmap.c)
// 0x0000000140981720
FT_UInt sub_0000000140981720(T1_CMapStd cmap, FT_UInt32 char_code)
{
    FT_UInt result = 0;

    if (char_code < 256)
    {
        FT_UInt code, n;
        const char* glyph_name;

        /* convert character code to Adobe SID string */
        code = cmap->code_to_sid[char_code];
        glyph_name = cmap->sid_to_string(code);

        /* look for the corresponding glyph name */
        for (n = 0; n < cmap->num_glyphs; n++)
        {
            const char* gname = cmap->glyph_names[n];

            if (gname && gname[0] == glyph_name[0] &&
                ft_strcmp(gname, glyph_name) == 0)
            {
                result = n;
                break;
            }
        }
    }

    return result;
}
