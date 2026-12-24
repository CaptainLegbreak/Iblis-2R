typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef char FT_Char;
typedef unsigned short FT_UShort;
typedef long FT_Fixed;
// FreeType FT_MemoryRec and the inlined ft_mem_free / FT_FREE
struct FT_MemoryRec_FT;
typedef FT_MemoryRec_FT* FT_Memory;
typedef void* (*FT_Alloc_Func)(FT_Memory memory, long size);
typedef void (*FT_Free_Func)(FT_Memory memory, void* block);
typedef void* (*FT_Realloc_Func)(FT_Memory memory, long cur_size, long new_size, void* block);
struct FT_MemoryRec_FT
{
    void* user;                             // 0x00
    FT_Alloc_Func alloc;                    // 0x08
    FT_Free_Func free;                      // 0x10
    FT_Realloc_Func realloc;                // 0x18
};
static inline void ft_mem_free(FT_Memory memory, const void* P)
{
    if (P)
        memory->free(memory, (void*)P);
}
#define FT_MEM_FREE(ptr) do { ft_mem_free(memory, (ptr)); (ptr) = 0; } while (0)
#define FT_FREE(ptr) FT_MEM_FREE(ptr)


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
// 0x000000014097B8B0
void sub_000000014097B8B0(TT_FaceRec_Post_FT* face)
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
