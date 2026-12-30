// cf2_getGlyphOutline from the published source of FreeType 2.9.1 (src/psaux/psfont.c, src/base/ftgloadr.c, src/psaux/psft.c, src/psaux/pserror.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2007-2014 Adobe Systems Incorporated.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2013-2014 Adobe Systems Incorporated.
// Copyright 2006-2013 Adobe Systems Incorporated.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

// 0x140980B40's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_140980B40 {
// FreeType's glyph builder close_contour (t1/cff builder): drops a contour that got no points, drops a last point
// that repeats the contour's first on-curve point, drops one-point contours, and records the contour's end point.
typedef short FT_Short;
typedef int FT_Int;
typedef int FT_Pos;   // long on Windows

struct FT_Vector_0000000140980B40
{
    FT_Pos x;   // 0x00
    FT_Pos y;   // 0x04
};

struct FT_Outline_0000000140980B40
{
    FT_Short n_contours;                        // 0x00
    FT_Short n_points;                          // 0x02
    FT_Vector_0000000140980B40* points;         // 0x08
    char* tags;                                 // 0x10
    FT_Short* contours;                         // 0x18
    int flags;                                  // 0x20
};

struct Builder_0000000140980B40
{
    void* memory;                               // 0x00
    void* face;                                 // 0x08
    void* glyph;                                // 0x10
    void* loader;                               // 0x18
    FT_Outline_0000000140980B40* base;          // 0x20
    FT_Outline_0000000140980B40* current;       // 0x28
};

// 0x0000000140980B40
static __declspec(noinline) void sub_0000000140980B40(Builder_0000000140980B40* builder)
{
    FT_Outline_0000000140980B40* outline = builder->current;
    FT_Int first;

    if (!outline)
        return;

    first = outline->n_contours <= 1 ? 0 : outline->contours[outline->n_contours - 2] + 1;

    /* in malformed fonts it can happen that a contour was started */
    /* but no points were added                                    */
    if (outline->n_contours && first == outline->n_points)
    {
        outline->n_contours--;
        return;
    }

    /* We must not include the last point in the path if it */
    /* is located on the first point.                       */
    if (outline->n_points > 1)
    {
        FT_Vector_0000000140980B40* p1 = outline->points + first;
        FT_Vector_0000000140980B40* p2 = outline->points + outline->n_points - 1;
        unsigned char* control = (unsigned char*)outline->tags + outline->n_points - 1;

        /* `delete' last point only if it coincides with the first    */
        /* point and if it is not a control point (which can happen). */
        if (p1->x == p2->x && p1->y == p2->y)
            if (*control == 1)
                outline->n_points--;
    }

    if (outline->n_contours > 0)
    {
        /* Don't add contours only consisting of one point, i.e., */
        /* check whether the first and the last point is the same. */
        if (first == outline->n_points - 1)
        {
            outline->n_contours--;
            outline->n_points--;
        }
        else
            outline->contours[outline->n_contours - 1] = (FT_Short)(outline->n_points - 1);
    }
}
}

#define CF2_Fixed  CF2_F16Dot16
#define FALSE  0
#define FT_ASSERT( condition )  do { } while ( 0 )
#define TRUE   1

enum
{
  FT_Err_Ok = 0
};

typedef signed int FT_Int32;
typedef int FT_Fast;
typedef signed long FT_Pos;
typedef struct FT_Vector_
{
  FT_Pos x; /* 0x000 */
  FT_Pos y; /* 0x004 */
} FT_Vector;
typedef struct FT_Outline_
{
  short n_contours;              /* 0x000 */
  short n_points;                /* 0x002 */
  unsigned char  unk0x004[0x24]; /* 0x004 */
} FT_Outline;
typedef unsigned char FT_Bool;
typedef unsigned int FT_UInt;
typedef int FT_Error;
typedef struct FT_GlyphLoadRec_
{
  FT_Outline outline;            /* 0x000 */
  unsigned char  unk0x028[0x10]; /* 0x028 */
  FT_UInt num_subglyphs;         /* 0x038 */
  unsigned char  unk0x03C[0xC];  /* 0x03C */
} FT_GlyphLoadRec, *FT_GlyphLoad;
typedef struct FT_GlyphLoaderRec_
{
  unsigned char  unk0x000[0x18]; /* 0x000 */
  FT_GlyphLoadRec base;          /* 0x018 */
  FT_GlyphLoadRec current;       /* 0x060 */
  unsigned char  unk0x0A8[0x8];  /* 0x0A8 */
} FT_GlyphLoaderRec, *FT_GlyphLoader;
typedef struct PS_Builder_ PS_Builder;
struct PS_Builder_
{
  unsigned char  unk0x000[0x18]; /* 0x000 */
  FT_GlyphLoader loader;         /* 0x018 */
  FT_Outline* base;              /* 0x020 */
  FT_Outline* current;           /* 0x028 */
  unsigned char  unk0x030[0x40]; /* 0x030 */
};
typedef struct PS_Decoder_
{
  PS_Builder builder;             /* 0x000 */
  unsigned char  unk0x070[0x370]; /* 0x070 */
} PS_Decoder;
typedef FT_Int32 CF2_F16Dot16;
typedef struct CF2_BufferRec_
{
  FT_Error* error;               /* 0x000 */
  unsigned char  unk0x008[0x18]; /* 0x008 */
} CF2_BufferRec, *CF2_Buffer;
typedef struct CF2_Matrix_
{
  unsigned char  unk0x000[0x10]; /* 0x000 */
  CF2_F16Dot16 tx;               /* 0x010 */
  CF2_F16Dot16 ty;               /* 0x014 */
} CF2_Matrix;
typedef struct CF2_FontRec_ CF2_FontRec, *CF2_Font;
typedef struct CF2_OutlineCallbacksRec_ CF2_OutlineCallbacksRec, *CF2_OutlineCallbacks;
struct CF2_OutlineCallbacksRec_
{
  unsigned char  unk0x000[0x20]; /* 0x000 */
  FT_Fast windingMomentum;       /* 0x020 */
  unsigned char  unk0x024[0xC];  /* 0x024 */
  FT_Error* error;               /* 0x030 */
};
typedef struct CF2_OutlineRec_
{
  CF2_OutlineCallbacksRec root; /* 0x000 */
  PS_Decoder* decoder;          /* 0x038 */
} CF2_OutlineRec, *CF2_Outline;
struct CF2_FontRec_
{
  unsigned char  unk0x000[0x8];   /* 0x000 */
  FT_Error error;                 /* 0x008 */
  unsigned char  unk0x00C[0xA4];  /* 0x00C */
  CF2_OutlineRec outline;         /* 0x0B0 */
  PS_Decoder* decoder;            /* 0x0F0 */
  unsigned char  unk0x0F8[0x9];   /* 0x0F8 */
  FT_Bool darkened;               /* 0x101 */
  unsigned char  unk0x102[0x32];  /* 0x102 */
  FT_Bool reverseWinding;         /* 0x134 */
  unsigned char  unk0x135[0x15B]; /* 0x135 */
};

// FT_GlyphLoader_Add
void sub_00000001409635E0(FT_GlyphLoader loader);   // 0x00000001409635E0
// iblis: differs FreeType prototype; this unit spells the record types its own way
// ps_builder_close_contour
__forceinline void call_140980B40(PS_Builder* a0) { callee_140980B40::sub_0000000140980B40((callee_140980B40::Builder_0000000140980B40*)a0); }
// cf2_font_setup
void sub_00000001409832C0(CF2_Font font, const CF2_Matrix* transform);   // 0x00000001409832C0
// cf2_interpT2CharString
void sub_0000000140986360(CF2_Font font, CF2_Buffer buf, CF2_OutlineCallbacks callbacks, const FT_Vector* translation, FT_Bool doingSeac, CF2_F16Dot16 curX, CF2_F16Dot16 curY, CF2_F16Dot16* width);   // 0x0000000140986360

static __forceinline void FT_GlyphLoader_Rewind(FT_GlyphLoader loader)
{
  FT_GlyphLoad  base    = &loader->base;
  FT_GlyphLoad  current = &loader->current;

  base->outline.n_points   = 0;
  base->outline.n_contours = 0;
  base->num_subglyphs      = 0;

  *current = *base;
}

static __forceinline void cf2_outline_reset(CF2_Outline outline)
{
  PS_Decoder*  decoder = outline->decoder;

  FT_ASSERT( decoder );

  outline->root.windingMomentum = 0;

  FT_GlyphLoader_Rewind( decoder->builder.loader );
}

static __forceinline void cf2_outline_close(CF2_Outline outline)
{
  PS_Decoder*  decoder = outline->decoder;

  FT_ASSERT( decoder );

  call_140980B40( &decoder->builder );

  sub_00000001409635E0( decoder->builder.loader );
}

static __forceinline void cf2_setError(FT_Error* error, FT_Error value)
{
  if ( error && !*error )
    *error = value;
}

// `__restrict` on `glyphWidth` is not in FreeType's source; it says what link-time code generation knew. Proof that nothing else here
// overlaps it: the function has one call, 0x140983E49 in 0x140983B40 (cf2_decoder_parse_charstrings), and its address is taken nowhere in
// the image. That call passes the address of the caller's own 4-byte local ([rsp+20h], `lea` at 0x140983E37, the only one), which goes to
// nothing else. The font record and its outline are on the heap, and the charstring buffer and the transform are other locals of the caller.
// 0x0000000140983710
FT_Error sub_0000000140983710(CF2_Font font, CF2_Buffer charstring, const CF2_Matrix* transform, CF2_F16Dot16* __restrict glyphWidth)
{
  FT_Error  lastError = FT_Err_Ok;

  FT_Vector  translation;

  CF2_Fixed  advWidth = 0;
  FT_Bool    needWinding;

  /* Note: use both integer and fraction for outlines.  This allows bbox */
  /*       to come out directly.                                         */

  translation.x = transform->tx;
  translation.y = transform->ty;

  /* set up values based on transform */
  sub_00000001409832C0( font, transform );
  if ( font->error )
    goto exit;                      /* setup encountered an error */

  /* reset darken direction */
  font->reverseWinding = FALSE;

  /* winding order only affects darkening */
  needWinding = font->darkened;

  while ( 1 )
  {
    /* reset output buffer */
    cf2_outline_reset( &font->outline );

    /* build the outline, passing the full translation */
    sub_0000000140986360( font,
                            charstring,
                            (CF2_OutlineCallbacks)&font->outline,
                            &translation,
                            FALSE,
                            0,
                            0,
                            &advWidth );

    if ( font->error )
      goto exit;

    if ( !needWinding )
      break;

    /* check winding order */
    if ( font->outline.root.windingMomentum >= 0 ) /* CFF is CCW */
      break;

    /* invert darkening and render again                            */
    /* TODO: this should be a parameter to getOutline-computeOffset */
    font->reverseWinding = TRUE;

    needWinding = FALSE;    /* exit after next iteration */
  }

  /* finish storing client outline */
  cf2_outline_close( &font->outline );

exit:
  /* FreeType just wants the advance width; there is no translation */
  *glyphWidth = advWidth;

  /* free resources and collect errors from objects we've used */
  cf2_setError( &font->error, lastError );

  return font->error;
}
