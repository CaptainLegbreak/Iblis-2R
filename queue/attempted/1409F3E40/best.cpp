#include "/home/claude/scripts/ft/psbuilder.h"
typedef long FT_Long;
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
#define FT_MEM_ZERO(dest, count) memset(dest, 0, (unsigned long long)(count))
#define FT_ZERO(p) FT_MEM_ZERO(p, sizeof(*(p)))

// FreeType PS_Builder (psaux.h); its fields are not touched here
struct PS_Builder_FT
{
    FT_Byte data[0x70];                     // 0x00
};

// FreeType PS_Decoder (psaux.h)
struct PS_Decoder_FT
{
    PS_Builder_FT builder;              // 0x0
    FT_Byte pad_70[0x2B0];
    void* cff;                          // 0x320
    void* current_subfont;              // 0x328
    void* cf2_instance;                 // 0x330
    FT_Pos* glyph_width;                // 0x338
    FT_Bool width_only;                 // 0x340
    FT_Byte pad_341[0x3];
    FT_Int num_hints;                   // 0x344
    FT_UInt num_locals;                 // 0x348
    FT_UInt num_globals;                // 0x34C
    FT_Int locals_bias;                 // 0x350
    FT_Int globals_bias;                // 0x354
    FT_Byte** locals;                   // 0x358
    FT_Byte** globals;                  // 0x360
    FT_Byte** glyph_names;              // 0x368
    FT_UInt num_glyphs;                 // 0x370
    int hint_mode;                      // 0x374
    FT_Byte pad_378[0x8];
    void* get_glyph_callback;           // 0x380
    void* free_glyph_callback;          // 0x388
    void* psnames;                      // 0x390
    FT_Int lenIV;                       // 0x398
    FT_Byte pad_39C[0x4];
    FT_UInt* locals_len;                // 0x3A0
    void* locals_hash;                  // 0x3A8
    FT_Byte pad_3B0[0x18];
    void* blend;                        // 0x3C8
    FT_Long* buildchar;                 // 0x3D0
    FT_UInt len_buildchar;              // 0x3D8
    FT_Byte pad_3DC[0x4];
};

// FreeType T1_DecoderRec (psaux.h), the fields copied here
struct T1_DecoderRec_FT
{
    FT_Byte builder[0x5F8];             // 0x0
    FT_Byte pad_5F8[0x60];
    void* psnames;                      // 0x658
    FT_Int num_glyphs;                  // 0x660
    FT_Byte pad_664[0x4];
    FT_Byte** glyph_names;              // 0x668
    FT_Int lenIV;                       // 0x670
    FT_Int num_subrs;                   // 0x674
    FT_Byte** subrs;                    // 0x678
    FT_UInt* subrs_len;                 // 0x680
    void* subrs_hash;                   // 0x688
    FT_Byte pad_690[0x58];
    void* blend;                        // 0x6E8
    int hint_mode;                      // 0x6F0
    FT_Byte pad_6F4[0x2C];
    FT_Long* buildchar;                 // 0x720
    FT_UInt len_buildchar;              // 0x728
    FT_Byte pad_72C[0x4];
    FT_Byte cf2_instance[0x10];         // 0x730
};
typedef T1_DecoderRec_FT* T1_Decoder;

// FreeType CFF_FontRec, only cf2_instance
struct CFF_FontRec_FT
{
    FT_Byte pad_0[0x1108];
    FT_Byte cf2_instance[0x10];         // 0x1108
};

// FreeType CFF_Decoder (psaux.h), the fields copied here
struct CFF_Decoder_FT
{
    FT_Byte builder[0xB0];              // 0x0
    CFF_FontRec_FT* cff;                // 0xB0
    FT_Byte pad_B8[0x2B0];
    FT_Pos glyph_width;                 // 0x368
    FT_Byte pad_36C[0x5];
    FT_Bool width_only;                 // 0x371
    FT_Byte pad_372[0x86];
    FT_UInt num_locals;                 // 0x3F8
    FT_UInt num_globals;                // 0x3FC
    FT_Int locals_bias;                 // 0x400
    FT_Int globals_bias;                // 0x404
    FT_Byte** locals;                   // 0x408
    FT_Byte** globals;                  // 0x410
    FT_Byte pad_418[0xC];
    int hint_mode;                      // 0x424
    FT_Byte pad_428[0x8];
    void* current_subfont;              // 0x430
    void* get_glyph_callback;           // 0x438
    void* free_glyph_callback;          // 0x440
};

// FreeType ps_builder_init (psobjs.c)
void sub_00000001409F3C70(PS_Builder_FT* ps_builder, void* builder, FT_Bool is_t1);   // 0x00000001409F3C70

// FreeType ps_decoder_init (psobjs.c)
// 0x00000001409F3E40
void sub_00000001409F3E40(PS_Decoder_FT* ps_decoder, void* decoder, FT_Bool is_t1)
{
    FT_ZERO(ps_decoder);

    if (is_t1)
    {
        T1_Decoder t1_decoder = (T1_Decoder)decoder;

        sub_00000001409F3C70(&ps_decoder->builder, &t1_decoder->builder, is_t1);

        ps_decoder->cf2_instance = &t1_decoder->cf2_instance;
        ps_decoder->psnames = t1_decoder->psnames;

        ps_decoder->num_glyphs = t1_decoder->num_glyphs;
        ps_decoder->glyph_names = t1_decoder->glyph_names;
        ps_decoder->hint_mode = t1_decoder->hint_mode;
        ps_decoder->blend = t1_decoder->blend;

        ps_decoder->num_locals = (FT_UInt)t1_decoder->num_subrs;
        ps_decoder->locals = t1_decoder->subrs;
        ps_decoder->locals_len = t1_decoder->subrs_len;
        ps_decoder->locals_hash = t1_decoder->subrs_hash;

        ps_decoder->buildchar = t1_decoder->buildchar;
        ps_decoder->len_buildchar = t1_decoder->len_buildchar;

        ps_decoder->lenIV = t1_decoder->lenIV;
    }
    else
    {
        CFF_Decoder_FT* cff_decoder = (CFF_Decoder_FT*)decoder;

        sub_00000001409F3C70(&ps_decoder->builder, &cff_decoder->builder, is_t1);

        ps_decoder->cff = cff_decoder->cff;
        ps_decoder->cf2_instance = &cff_decoder->cff->cf2_instance;
        ps_decoder->current_subfont = cff_decoder->current_subfont;

        ps_decoder->num_globals = cff_decoder->num_globals;
        ps_decoder->globals = cff_decoder->globals;
        ps_decoder->globals_bias = cff_decoder->globals_bias;
        ps_decoder->num_locals = cff_decoder->num_locals;
        ps_decoder->locals = cff_decoder->locals;
        ps_decoder->locals_bias = cff_decoder->locals_bias;

        ps_decoder->glyph_width = &cff_decoder->glyph_width;
        ps_decoder->width_only = cff_decoder->width_only;

        ps_decoder->hint_mode = cff_decoder->hint_mode;

        ps_decoder->get_glyph_callback = cff_decoder->get_glyph_callback;
        ps_decoder->free_glyph_callback = cff_decoder->free_glyph_callback;
    }
}
