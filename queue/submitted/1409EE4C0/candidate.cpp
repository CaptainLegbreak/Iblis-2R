typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef char FT_Char;
typedef unsigned short FT_UShort;
typedef long FT_Fixed;
#include "/home/claude/scripts/ft/ftmem.h"

// FreeType TT_Post_20Rec
struct TT_Post_20Rec_FT
{
    FT_UShort num_glyphs;                   // 0x00
    FT_UShort num_names;                    // 0x02
    FT_UShort* glyph_indices;               // 0x08
    FT_Char** glyph_names;                  // 0x10
};
// FreeType TT_Post_25Rec
struct TT_Post_25Rec_FT
{
    FT_UShort num_glyphs;                   // 0x00
    FT_Char* offsets;                       // 0x08
};
// FreeType TT_Post_NamesRec
struct TT_Post_NamesRec_FT
{
    FT_Bool loaded;                         // 0x00
    union
    {
        TT_Post_20Rec_FT format_20;
        TT_Post_25Rec_FT format_25;
    } names;                                // 0x08
};
// FreeType TT_FaceRec, only what this function uses
struct TT_FaceRec_Post_FT
{
    char unk0x000[0x98];
    FT_Memory memory;                       // 0x098 (root.memory)
    char unk0x0A0[0x270 - 0xA0];
    FT_Fixed FormatType;                    // 0x270 (postscript.FormatType)
    char unk0x274[0x350 - 0x274];
    TT_Post_NamesRec_FT postscript_names;   // 0x350
};

// FreeType tt_face_free_ps_names
// 0x00000001409EE4C0
void sub_00000001409EE4C0(TT_FaceRec_Post_FT* face)
{
    FT_Memory memory = face->memory;
    TT_Post_NamesRec_FT* names = &face->postscript_names;
    FT_Fixed format;

    if (names->loaded)
    {
        format = face->FormatType;

        if (format == 0x00020000L)
        {
            TT_Post_20Rec_FT* table = &names->names.format_20;
            FT_UShort n;

            FT_FREE(table->glyph_indices);
            table->num_glyphs = 0;

            for (n = 0; n < table->num_names; n++)
                FT_FREE(table->glyph_names[n]);

            FT_FREE(table->glyph_names);
            table->num_names = 0;
        }
        else if (format == 0x00025000L)
        {
            TT_Post_25Rec_FT* table = &names->names.format_25;

            FT_FREE(table->offsets);
            table->num_glyphs = 0;
        }
    }
    names->loaded = 0;
}
