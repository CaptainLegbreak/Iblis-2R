typedef unsigned char FT_Byte;
typedef int FT_Int;
typedef int FT_Error;
typedef unsigned int FT_UInt;
typedef long FT_Pos;

// FreeType CFF_SubFontRec (cfftypes.h), the fields read here
struct CFF_SubFontRec_FT
{
    FT_Byte pad_0[0x2C];
    FT_Int charstring_type;                 // 0x2C font_dict.charstring_type
    FT_Byte pad_30[0x220 - 0x30];
    FT_Pos default_width;                   // 0x220 private_dict.default_width
    FT_Pos nominal_width;                   // 0x224 private_dict.nominal_width
    FT_Byte pad_228[0x2A0 - 0x228];
    FT_UInt local_subrs_count;              // 0x2A0 local_subrs_index.count
    FT_Byte pad_2A4[0x2C0 - 0x2A4];
    FT_Byte** local_subrs;                  // 0x2C0
};
typedef CFF_SubFontRec_FT* CFF_SubFont;

// FreeType FT_Service_CFFLoadRec (svcfftl.h), only fd_select_get
struct FT_Service_CFFLoadRec_FT
{
    void* get_standard_encoding;            // 0x00
    void* load_private_dict;                // 0x08
    FT_Byte (*fd_select_get)(void* fdselect, FT_UInt glyph_index);   // 0x10
};
typedef const FT_Service_CFFLoadRec_FT* FT_Service_CFFLoad;

// FreeType CFF_FontRec, the fields read here
struct CFF_FontRec_FT
{
    FT_Byte pad_0[0x5E0];
    CFF_SubFontRec_FT top_font;             // 0x5E0
    FT_Byte pad_8A8[0x8B0 - 0x5E0 - sizeof(CFF_SubFontRec_FT)];
    FT_UInt num_subfonts;                   // 0x8B0
    CFF_SubFont subfonts[256];              // 0x8B8
    FT_Byte fd_select[0x30];                // 0x10B8
    FT_Service_CFFLoad cffload;             // 0x10E8
};
typedef CFF_FontRec_FT* CFF_Font;

// FreeType face, only extra.data
struct CFF_FaceRec_FT
{
    FT_Byte pad_0[0x3A8];
    void* extra_data;                       // 0x3A8
};

// FreeType FT_SizeRec / internal
struct FT_Size_InternalRec_FT
{
    void* module_data;                      // 0x00
};
struct FT_SizeRec_FT
{
    FT_Byte pad_0[0x38];
    FT_Size_InternalRec_FT* internal;       // 0x38
};
typedef FT_SizeRec_FT* CFF_Size;

// FreeType CFF_InternalRec
struct CFF_InternalRec_FT
{
    void* topfont;                          // 0x00
    void* subfonts[256];                    // 0x08
};
typedef CFF_InternalRec_FT* CFF_Internal;

// FreeType CFF_Decoder (psaux.h), the fields used here
struct CFF_Decoder_FT
{
    FT_Byte pad_0[0x8];
    CFF_FaceRec_FT* face;                   // 0x08 builder.face
    FT_Byte pad_10[0x60 - 0x10];
    void* hints_funcs;                      // 0x60 builder.hints_funcs
    void* hints_globals;                    // 0x68 builder.hints_globals
    FT_Byte pad_70[0xB0 - 0x70];
    CFF_Font cff;                           // 0xB0
    FT_Byte pad_B8[0x368 - 0xB8];
    FT_Pos glyph_width;                     // 0x368
    FT_Pos nominal_width;                   // 0x36C
    FT_Byte pad_370[0x3F8 - 0x370];
    FT_UInt num_locals;                     // 0x3F8
    FT_UInt num_globals;                    // 0x3FC
    FT_Int locals_bias;                     // 0x400
    FT_Int globals_bias;                    // 0x404
    FT_Byte** locals;                       // 0x408
    FT_Byte** globals;                      // 0x410
    FT_Byte pad_418[0x430 - 0x418];
    CFF_SubFont current_subfont;            // 0x430
};

// FreeType cff_compute_bias (cffdecode.c)
static __forceinline FT_Int cff_compute_bias(FT_Int in_charstring_type, FT_UInt num_subrs)
{
    FT_Int result;

    if (in_charstring_type == 1)
        result = 0;
    else if (num_subrs < 1240)
        result = 107;
    else if (num_subrs < 33900U)
        result = 1131;
    else
        result = 32768U;

    return result;
}

// FreeType cff_decoder_prepare (cffdecode.c)
// 0x0000000140982260
FT_Error sub_0000000140982260(CFF_Decoder_FT* decoder, CFF_Size size, FT_UInt glyph_index)
{
    CFF_Decoder_FT* builder = decoder;
    CFF_Font cff = (CFF_Font)builder->face->extra_data;
    CFF_SubFont sub = &cff->top_font;
    FT_Error error = 0;

    FT_Service_CFFLoad cffload = cff->cffload;

    /* manage CID fonts */
    if (cff->num_subfonts)
    {
        FT_Byte fd_index = cffload->fd_select_get(&cff->fd_select, glyph_index);

        if (fd_index >= cff->num_subfonts)
        {
            error = 3; /* Invalid_File_Format */
            goto Exit;
        }

        sub = cff->subfonts[fd_index];

        if (builder->hints_funcs && size)
        {
            CFF_Size ftsize = size;
            CFF_Internal internal = (CFF_Internal)ftsize->internal->module_data;

            /* for CFFs without subfonts, this value has already been set */
            builder->hints_globals = (void*)internal->subfonts[fd_index];
        }
    }

    decoder->num_locals = sub->local_subrs_count;
    decoder->locals = sub->local_subrs;
    decoder->locals_bias = cff_compute_bias(
        decoder->cff->top_font.charstring_type,
        decoder->num_locals);

    decoder->glyph_width = sub->default_width;
    decoder->nominal_width = sub->nominal_width;

    decoder->current_subfont = sub;

Exit:
    return error;
}
