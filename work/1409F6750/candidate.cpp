// cf2_decoder_parse_charstrings from the published source of FreeType 2.9.1
// (src/psaux/psft.c), with record types cut down to the fields used here.
// This is FreeType's own code, not a reconstruction.
// Copyright 2013-2018 Adobe Systems Incorporated.
// Copyright 2013-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project and may only be used, modified,
// and distributed under the terms of the FreeType project license.

extern "C" int __GSHandlerCheck(void*, void*, void*, void*); // 0x14156EC14
extern "C" unsigned __int64 __security_cookie; // 0x14198B178
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
#include <intrin.h>

typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef signed char FT_Char;
typedef short FT_Short;
typedef unsigned short FT_UShort;
typedef int FT_Int;
typedef unsigned int FT_UInt;
typedef int FT_Error;
typedef int FT_Int32;
typedef int FT_Fixed;
typedef int FT_Pos;
typedef int FT_Long;
typedef unsigned long FT_ULong;
typedef unsigned int FT_UInt32;
typedef long long FT_Offset;
typedef void* FT_Pointer;
typedef struct FT_MemoryRec_* FT_Memory;
typedef void (*FT_Generic_Finalizer)(void* object);
typedef struct FT_GenericRec_
{
    void* data;                             // 0x00
    FT_Generic_Finalizer finalizer;         // 0x08
} FT_Generic;

struct FT_MemoryRec_
{
    void* user;                             // 0x00
    void* (*alloc)(FT_Memory memory, long size); // 0x08
    void (*free)(FT_Memory memory, void* block); // 0x10
    void* (*realloc)(FT_Memory memory, long cur_size, long new_size, void* block); // 0x18
};

enum
{
    FT_Err_Ok = 0,
    FT_Err_Invalid_File_Format = 3,
    FT_Err_Invalid_Table = 8,
    FT_Err_Invalid_Size_Handle = 0x24,
    FT_Err_Out_Of_Memory = 0x40,
    FT_Err_Glyph_Too_Big = 0xa4
};
#define FT_THROW(e) (e)
#define FT_ERR(e) (e)
#define Invalid_File_Format FT_Err_Invalid_File_Format
#define Invalid_Table FT_Err_Invalid_Table
#define Invalid_Size_Handle FT_Err_Invalid_Size_Handle
#define Out_Of_Memory FT_Err_Out_Of_Memory
#define Glyph_Too_Big FT_Err_Glyph_Too_Big
#define FT_ASSERT(c) ((void)0)
#define FT_ERROR(x) ((void)0)
#define FT_ZERO(p) memset(p, 0, sizeof(*(p)))
#define ADD_INT32(a, b) ((FT_Int32)((FT_UInt32)(a) + (FT_UInt32)(b)))

static __forceinline void* ft_mem_qalloc(FT_Memory memory, long size, int* p_error)
{
    int error = 0;
    void* block = 0;
    if (size > 0)
    {
        block = memory->alloc(memory, size);
        if (!block)
            error = 0x40;
    }
    else if (size < 0)
        error = 6;
    *p_error = error;
    return block;
}

static __forceinline void* ft_mem_alloc(FT_Memory memory, long size, int* p_error)
{
    int error;
    void* block = ft_mem_qalloc(memory, size, &error);
    if (!error && size > 0)
        memset(block, 0, (unsigned long long)size);
    *p_error = error;
    return block;
}

#define FT_MEM_SET_ERROR(cond) ((cond), error != 0)
#define FT_ALLOC(ptr, size) FT_MEM_SET_ERROR((ptr) = (decltype(ptr))ft_mem_alloc(memory, (long)(size), &error))

typedef int CF2_Int;
typedef unsigned int CF2_UInt;
typedef FT_Fixed CF2_Fixed;
typedef FT_Int32 CF2_F16Dot16;

#define CF2_FlagsHinted 1
#define CF2_FlagsDarkened 2

struct FT_Vector_
{
    FT_Pos x;                               // 0x00
    FT_Pos y;                               // 0x04
};
typedef FT_Vector_ FT_Vector;

struct FT_Face_InternalRec_FT
{
    char pad00[0x50];
    FT_Char no_stem_darkening;              // 0x50
};

struct PS_DriverRec_FT
{
    char pad00[0x3c];
    FT_Bool no_stem_darkening;              // 0x3c
    char pad3d[3];
    FT_Int darken_params[8];                // 0x40
};

struct CFF_GlyphSlotRec_FT
{
    char pad00[0xf8];
    FT_Bool hint;                           // 0xf8
    FT_Bool scaled;                         // 0xf9
    char padfa[2];
    FT_Fixed x_scale;                       // 0xfc
    FT_Fixed y_scale;                       // 0x100
};
typedef CFF_GlyphSlotRec_FT* CFF_GlyphSlot;

struct FT_FaceRec_FT
{
    char pad00[0x68];
    FT_UShort units_per_EM;                 // 0x68
    char pad6a[0x90 - 0x6a];
    PS_DriverRec_FT* driver;                // 0x90
    char pad98[0xd0 - 0x98];
    FT_Face_InternalRec_FT* internal;       // 0xd0
    char padD8[0x3c8 - 0xd8];
    FT_Bool is_cff2;                        // 0x3c8
};
typedef FT_FaceRec_FT* FT_Face;

struct CFF_FontRec_FT
{
    char pad00[0x10e8];
    const void* cffload;                    // 0x10e8
};
typedef CFF_FontRec_FT* CFF_Font;
typedef void* CFF_SubFont;

struct PS_Decoder_Zone_
{
    FT_Byte* base;                          // 0x00
    FT_Byte* limit;                         // 0x08
    FT_Byte* cursor;                        // 0x10
};

struct PS_Builder_FuncsRec_FT
{
    void* init;                             // 0x00
    void* done;                             // 0x08
};

struct PS_Builder_Rec_FT
{
    FT_Memory memory;                       // 0x00
    FT_Face face;                           // 0x08
    CFF_GlyphSlot glyph;                    // 0x10
    void* loader;                           // 0x18
    void* base;                             // 0x20
    void* current;                          // 0x28
    FT_Pos* pos_x;                          // 0x30
    FT_Pos* pos_y;                          // 0x38
    FT_Vector* left_bearing;                // 0x40
    FT_Vector* advance;                     // 0x48
    void* bbox;                             // 0x50
    FT_Bool path_begun;                     // 0x58
    FT_Bool load_points;                    // 0x59
    FT_Bool no_recurse;                     // 0x5a
    FT_Bool metrics_only;                   // 0x5b
    FT_Bool is_t1;                          // 0x5c
    char pad5d[3];
    PS_Builder_FuncsRec_FT funcs;           // 0x60
};
typedef PS_Builder_Rec_FT* PS_Builder;

struct PS_Decoder_Rec_FT
{
    PS_Builder_Rec_FT builder;              // 0x00
    FT_Fixed stack[49];                     // 0x70
    char pad134[4];
    FT_Fixed* top;                          // 0x138
    PS_Decoder_Zone_ zones[17];             // 0x140
    PS_Decoder_Zone_* zone;                 // 0x2d8
    FT_Int flex_state;                      // 0x2e0
    FT_Int num_flex_vectors;                // 0x2e4
    FT_Vector flex_vectors[7];              // 0x2e8
    CFF_Font cff;                           // 0x320
    CFF_SubFont current_subfont;            // 0x328
    FT_Generic* cf2_instance;               // 0x330
    FT_Pos* glyph_width;                    // 0x338
    FT_Bool width_only;                     // 0x340
    char pad341[3];
    FT_Int num_hints;                       // 0x344
    FT_UInt num_locals;                     // 0x348
    FT_UInt num_globals;                    // 0x34c
    FT_Int locals_bias;                     // 0x350
    FT_Int globals_bias;                    // 0x354
};
typedef PS_Decoder_Rec_FT* PS_Decoder;

struct CF2_CallbackParamsRec_;
typedef struct CF2_CallbackParamsRec_* CF2_CallbackParams;
typedef struct CF2_OutlineCallbacksRec_* CF2_OutlineCallbacks;
typedef void (*CF2_Callback_Type)(CF2_OutlineCallbacks callbacks, const CF2_CallbackParams params);

struct CF2_OutlineCallbacksRec_
{
    CF2_Callback_Type moveTo;               // 0x00
    CF2_Callback_Type lineTo;               // 0x08
    CF2_Callback_Type quadTo;               // 0x10
    CF2_Callback_Type cubeTo;               // 0x18
    CF2_Int windingMomentum;                // 0x20
    char pad24[4];
    FT_Memory memory;                       // 0x28
    FT_Error* error;                        // 0x30
};

struct CF2_OutlineRec_
{
    CF2_OutlineCallbacksRec_ root;          // 0x00
    PS_Decoder decoder;                     // 0x38
};
typedef CF2_OutlineRec_* CF2_Outline;

struct CF2_FontRec_
{
    FT_Memory memory;                       // 0x00
    FT_Error error;                         // 0x08
    FT_Bool isT1;                           // 0x0c
    FT_Bool isCFF2;                         // 0x0d
    char pad0e[2];
    CF2_Int renderingFlags;                 // 0x10
    char pad14[0xa0 - 0x14];
    CF2_Int unitsPerEm;                     // 0xa0
    char padA4[0xb0 - 0xa4];
    CF2_OutlineRec_ outline;                // 0xb0
    PS_Decoder decoder;                     // 0xf0
    char padF8[0x104 - 0xf8];
    FT_Int darkenParams[8];                 // 0x104
    char pad124[0x288 - 0x124];
    const void* cffload;                    // 0x288
};
typedef CF2_FontRec_* CF2_Font;

struct CF2_Matrix_
{
    CF2_F16Dot16 a;                         // 0x00
    CF2_F16Dot16 b;                         // 0x04
    CF2_F16Dot16 c;                         // 0x08
    CF2_F16Dot16 d;                         // 0x0c
    CF2_F16Dot16 tx;                        // 0x10
    CF2_F16Dot16 ty;                        // 0x14
};
typedef CF2_Matrix_ CF2_Matrix;

struct CF2_BufferRec_
{
    FT_Error* error;                        // 0x00
    const FT_Byte* start;                   // 0x08
    const FT_Byte* end;                     // 0x10
    const FT_Byte* ptr;                     // 0x18
};
typedef CF2_BufferRec_* CF2_Buffer;

extern "C" void sub_00000001409F6530(void* object); // 0x00000001409F6530
extern "C" void sub_00000001409F6590(CF2_OutlineCallbacks callbacks, const CF2_CallbackParams params); // 0x00000001409F6590
extern "C" void sub_00000001409F65B0(CF2_OutlineCallbacks callbacks, const CF2_CallbackParams params); // 0x00000001409F65B0
extern "C" void sub_00000001409F6610(CF2_OutlineCallbacks callbacks, const CF2_CallbackParams params); // 0x00000001409F6610
extern "C" FT_Error sub_00000001409F6320(CF2_Font font, CF2_Buffer buf, const CF2_Matrix* transform, CF2_F16Dot16* glyphWidth); // 0x00000001409F6320

static __forceinline void cf2_outline_init(CF2_Outline outline, FT_Memory memory, FT_Error* error)
{
    FT_ZERO(outline);

    outline->root.memory = memory;
    outline->root.error = error;

    outline->root.moveTo = sub_00000001409F6590;
    outline->root.lineTo = sub_00000001409F65B0;
    outline->root.cubeTo = sub_00000001409F6610;
}

static __forceinline void cf2_getScaleAndHintFlag(PS_Decoder decoder, CF2_Fixed* x_scale, CF2_Fixed* y_scale, FT_Bool* hinted, FT_Bool* scaled)
{
    FT_ASSERT(decoder && decoder->builder.glyph);
    *hinted = decoder->builder.glyph->hint;
    *scaled = decoder->builder.glyph->scaled;

    if (*hinted)
    {
        *x_scale = ADD_INT32(decoder->builder.glyph->x_scale, 32) / 64;
        *y_scale = ADD_INT32(decoder->builder.glyph->y_scale, 32) / 64;
    }
    else
    {
        *x_scale = 0x0400;
        *y_scale = 0x0400;
    }
}

static __forceinline FT_UShort cf2_getUnitsPerEm(PS_Decoder decoder)
{
    FT_ASSERT(decoder && decoder->builder.face);
    return decoder->builder.face->units_per_EM;
}

#define cf2_intToFixed(x) ((CF2_Fixed)((x) << 16))
static __forceinline FT_Long FT_DivFix(FT_Long a_, FT_Long b_)
{
    FT_Int s = 1;
    unsigned long long a = (unsigned long long)a_;
    unsigned long long b = (unsigned long long)b_;
    unsigned long long q;
    FT_Long q_;

    if (a_ < 0)
    {
        a = 0U - a;
        s = -s;
    }
    if (b_ < 0)
    {
        b = 0U - b;
        s = -s;
    }

    q = b > 0 ? ((a << 16) + (b >> 1)) / b : 0x7FFFFFFFUL;

    q_ = (FT_Long)q;
    return s < 0 ? -q_ : q_;
}
#define CF2_MAX_SIZE cf2_intToFixed(2000)

static __forceinline FT_Error cf2_checkTransform(const CF2_Matrix* transform, CF2_Int unitsPerEm)
{
    CF2_Fixed maxScale;
    FT_ASSERT(unitsPerEm > 0);

    if (transform->a <= 0 || transform->d <= 0)
        return FT_THROW(Invalid_Size_Handle);

    if (unitsPerEm > 0x7FFF)
        return FT_THROW(Glyph_Too_Big);

    maxScale = FT_DivFix(CF2_MAX_SIZE, cf2_intToFixed(unitsPerEm));

    if (transform->a > maxScale || transform->d > maxScale)
        return FT_THROW(Glyph_Too_Big);

    return FT_Err_Ok;
}

static __forceinline void cf2_setGlyphWidth(CF2_Outline outline, CF2_Fixed width)
{
    PS_Decoder decoder = outline->decoder;
    FT_ASSERT(decoder);

    if (!decoder->builder.is_t1)
        *decoder->glyph_width = (FT_Short)(((FT_UInt32)width + 0x8000) >> 16);
}

// 0x00000001409F6750
FT_Error sub_00000001409F6750(PS_Decoder decoder, FT_Byte* charstring_base, FT_ULong charstring_len)
{
    FT_Memory memory;
    FT_Error error = FT_Err_Ok;
    CF2_Font font;

    FT_Bool is_t1 = decoder->builder.is_t1;

    FT_ASSERT(decoder && (is_t1 || decoder->cff));

    if (is_t1 && !decoder->current_subfont)
    {
        FT_ERROR(("cf2_decoder_parse_charstrings (Type 1): SubFont missing\n"));
        return FT_THROW(Invalid_Table);
    }

    memory = decoder->builder.memory;

    font = (CF2_Font)decoder->cf2_instance->data;

    if (!decoder->cf2_instance->data)
    {
        decoder->cf2_instance->finalizer = (FT_Generic_Finalizer)sub_00000001409F6530;

        if (FT_ALLOC(decoder->cf2_instance->data, sizeof(CF2_FontRec_)))
            return FT_THROW(Out_Of_Memory);

        font = (CF2_Font)decoder->cf2_instance->data;

        font->memory = memory;

        if (!is_t1)
            font->cffload = (const void*)decoder->cff->cffload;

        cf2_outline_init(&font->outline, font->memory, &font->error);
    }

    font->decoder = decoder;
    font->outline.decoder = decoder;

    {
        FT_Error error2 = FT_Err_Ok;
        CF2_BufferRec_ buf;
        CF2_Matrix transform;
        CF2_F16Dot16 glyphWidth;
        FT_Bool hinted;
        FT_Bool scaled;
        transform.b = 0; transform.c = 0;
        PS_Builder builder = &decoder->builder;
        PS_DriverRec_FT* driver = builder->face->driver;
        FT_Face_InternalRec_FT* internal = builder->face->internal;
        transform.tx = 0; transform.ty = 0;
        FT_Bool no_stem_darkening_driver = driver->no_stem_darkening;
        FT_Char no_stem_darkening_font = internal->no_stem_darkening;
        FT_ZERO(&buf);
        buf.start = buf.ptr = charstring_base;
        buf.end = charstring_base + charstring_len;

        cf2_getScaleAndHintFlag(decoder, &transform.a, &transform.d, &hinted, &scaled);

        if (is_t1)
            font->isCFF2 = 0;
        else
            font->isCFF2 = builder->face->is_cff2;

        font->isT1 = is_t1;

        font->renderingFlags = 0;
        if (hinted)
            font->renderingFlags |= CF2_FlagsHinted;
        if (scaled && (!no_stem_darkening_font ||
                       (no_stem_darkening_font < 0 && !no_stem_darkening_driver)))
            font->renderingFlags |= CF2_FlagsDarkened;

        font->darkenParams[0] = driver->darken_params[0];
        font->darkenParams[1] = driver->darken_params[1];
        font->darkenParams[2] = driver->darken_params[2];
        font->darkenParams[3] = driver->darken_params[3];
        font->darkenParams[4] = driver->darken_params[4];
        font->darkenParams[5] = driver->darken_params[5];
        font->darkenParams[6] = driver->darken_params[6];
        font->darkenParams[7] = driver->darken_params[7];

        font->unitsPerEm = (CF2_Int)cf2_getUnitsPerEm(decoder);

        if (scaled)
        {
            error2 = cf2_checkTransform(&transform, font->unitsPerEm);
            if (error2)
                return error2;
        }

        error2 = sub_00000001409F6320(font, &buf, &transform, &glyphWidth);
        if (error2)
            return FT_ERR(Invalid_File_Format);

        cf2_setGlyphWidth(&font->outline, glyphWidth);

        return FT_Err_Ok;
    }
}
