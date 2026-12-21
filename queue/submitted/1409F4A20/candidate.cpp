#include "/home/claude/scripts/ft/psbuilder.h"
typedef int FT_Error;
typedef long FT_Long;
#include "/home/claude/scripts/ft/ftmodule.h"
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
#define FT_MEM_ZERO(dest, count) memset(dest, 0, (unsigned long long)(count))
#define FT_ZERO(p) FT_MEM_ZERO(p, sizeof(*(p)))

// FreeType FT_FaceRec fields used here (num_glyphs, driver); memory comes through FT_FaceRec_FT
struct FT_FaceRec_Driver_FT
{
    FT_Long num_faces;                      // 0x00
    FT_Long face_index;                     // 0x04
    FT_Long face_flags;                     // 0x08
    FT_Long style_flags;                    // 0x0C
    FT_Long num_glyphs;                     // 0x10
    FT_Byte pad_14[0x90 - 0x14];
    FT_Module driver;                       // 0x90
};

// FreeType T1_BuilderRec (psaux.h)
struct T1_BuilderRec_FT
{
    FT_Memory memory;                       // 0x00
    FT_Face face;                           // 0x08
    FT_GlyphSlot glyph;                     // 0x10
    FT_GlyphLoader loader;                  // 0x18
    FT_Outline_FT* base;                    // 0x20
    FT_Outline_FT* current;                 // 0x28
    FT_Pos pos_x;                           // 0x30
    FT_Pos pos_y;                           // 0x34
    FT_Vector_FT left_bearing;              // 0x38
    FT_Vector_FT advance;                   // 0x40
    FT_BBox_FT bbox;                        // 0x48
    int parse_state;                        // 0x58
    FT_Bool load_points;                    // 0x5C
    FT_Bool no_recurse;                     // 0x5D
    FT_Bool metrics_only;                   // 0x5E
    void* hints_funcs;                      // 0x60
    void* hints_globals;                    // 0x68
    Builder_FuncsRec_FT funcs;              // 0x70
};
typedef T1_BuilderRec_FT* T1_Builder;

// FreeType T1_Decoder_FuncsRec (psaux.h)
struct T1_Decoder_FuncsRec_FT
{
    void* init;                             // 0x00
    void* done;                             // 0x08
    void* parse_charstrings_old;            // 0x10
    void* parse_metrics;                    // 0x18
};

typedef void* PS_Blend;
typedef void* T1_Decoder_Callback;
typedef const void* FT_Service_PsCMaps;

// FreeType T1_DecoderRec (psaux.h), the fields set here
struct T1_DecoderRec_FT
{
    T1_BuilderRec_FT builder;               // 0x00
    FT_Byte pad_B0[0x658 - 0xB0];
    FT_Service_PsCMaps psnames;             // 0x658
    FT_UInt num_glyphs;                     // 0x660
    FT_Byte** glyph_names;                  // 0x668
    FT_Byte pad_670[0x6E8 - 0x670];
    PS_Blend blend;                         // 0x6E8
    int hint_mode;                          // 0x6F0
    T1_Decoder_Callback parse_callback;     // 0x6F8
    T1_Decoder_FuncsRec_FT funcs;           // 0x700
    FT_Byte pad_720[0x740 - 0x720];
};
typedef T1_DecoderRec_FT* T1_Decoder;

// FreeType t1_builder_funcs / t1_decoder_funcs (psauxmod.c)
extern const Builder_FuncsRec_FT g_00000001416602E0;   // 0x00000001416602E0
extern const T1_Decoder_FuncsRec_FT g_0000000141660340;   // 0x0000000141660340

// FreeType t1_builder_init (psobjs.c), inlined here
static __forceinline void t1_builder_init(T1_Builder builder, FT_Face face, FT_Size size, FT_GlyphSlot glyph, FT_Bool hinting)
{
    builder->parse_state = 0; /* T1_Parse_Start */
    builder->load_points = 1;

    builder->face = face;
    builder->glyph = glyph;
    builder->memory = face->memory;

    if (glyph)
    {
        FT_GlyphLoader loader = glyph->internal->loader;

        builder->loader = loader;
        builder->base = &loader->base.outline;
        builder->current = &loader->current.outline;
        FT_GlyphLoader_Rewind(loader);

        builder->hints_globals = size->internal->module_data;
        builder->hints_funcs = 0;

        if (hinting)
            builder->hints_funcs = glyph->internal->glyph_hints;
    }

    builder->pos_x = 0;
    builder->pos_y = 0;

    builder->left_bearing.x = 0;
    builder->left_bearing.y = 0;
    builder->advance.x = 0;
    builder->advance.y = 0;

    builder->funcs = g_00000001416602E0;
}

// FreeType t1_decoder_init (t1decode.c)
// 0x00000001409F4A20
FT_Error sub_00000001409F4A20(T1_Decoder decoder, FT_Face face, FT_Size size, FT_GlyphSlot slot, FT_Byte** glyph_names, PS_Blend blend, FT_Bool hinting, int hint_mode, T1_Decoder_Callback parse_callback)
{
    FT_ZERO(decoder);

    /* retrieve PSNames interface from list of current modules */
    {
        FT_Service_PsCMaps psnames;

        /* FT_FACE_FIND_GLOBAL_SERVICE( face, psnames, POSTSCRIPT_CMAPS ) */
        {
            FT_Module module_ = ((FT_FaceRec_Driver_FT*)face)->driver;
            FT_Pointer _tmp_;

            _tmp_ = ft_module_get_service(module_, "postscript-cmaps", 1);
            psnames = (FT_Service_PsCMaps)_tmp_;
        }
        if (!psnames)
        {
            return 7; /* Unimplemented_Feature */
        }

        decoder->psnames = psnames;
    }

    t1_builder_init(&decoder->builder, face, size, slot, hinting);

    /* decoder->buildchar and decoder->len_buildchar have to be  */
    /* initialized by the caller since we cannot know the length */
    /* of the BuildCharArray                                     */

    decoder->num_glyphs = (FT_UInt)((FT_FaceRec_Driver_FT*)face)->num_glyphs;
    decoder->glyph_names = glyph_names;
    decoder->hint_mode = hint_mode;
    decoder->blend = blend;
    decoder->parse_callback = parse_callback;

    decoder->funcs = g_0000000141660340;

    return 0;
}
