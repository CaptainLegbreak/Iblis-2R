// cf2_font_setup from the published source of FreeType 2.9.1 (src/psaux/psfont.c, src/psaux/psft.c, src/base/ftcalc.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2007-2014 Adobe Systems Incorporated.
// Copyright 2013-2014 Adobe Systems Incorporated.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" int memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);

#define FALSE  0
#define CF2_Fixed  CF2_F16Dot16
#define CF2_UInt  FT_UFast
#define NULL  0
#define TRUE   1
#define FT_FACE( x )          ( (FT_Face)(x) )
#define FT_ASSERT( condition )  do { } while ( 0 )
#define cf2_intToFixed( i )                                              \
          ( (CF2_Fixed)( (FT_UInt32)(i) << 16 ) )
#define CF2_FlagsHinted    1
#define ft_memcmp   memcmp
#define CF2_FlagsDarkened  2
#define CF2_Int   FT_Fast
#define FT_MAX( a, b )  ( (a) > (b) ? (a) : (b) )
#define MUL_INT32( a, b )                               \
          (FT_Int32)( (FT_UInt32)(a) * (FT_UInt32)(b) )

typedef signed int FT_Int32;
typedef unsigned int FT_UInt32;
typedef int FT_Fast;
typedef unsigned int FT_UFast;
typedef unsigned __int64 FT_UInt64;
typedef signed long FT_Pos;
typedef unsigned char FT_Bool;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_SizeRec_* FT_Size;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x80]; /* 0x000 */
  FT_Size size;                  /* 0x080 */
  unsigned char  unk0x088[0x50]; /* 0x088 */
} FT_FaceRec;
typedef struct FT_Size_Metrics_
{
  unsigned char  unk0x000[0x2];  /* 0x000 */
  FT_UShort y_ppem;              /* 0x002 */
  unsigned char  unk0x004[0x18]; /* 0x004 */
} FT_Size_Metrics;
typedef struct FT_SizeRec_
{
  FT_Face face;                  /* 0x000 */
  unsigned char  unk0x008[0x10]; /* 0x008 */
  FT_Size_Metrics metrics;       /* 0x018 */
  unsigned char  unk0x034[0xC];  /* 0x034 */
} FT_SizeRec;
typedef struct PS_BlendRec_
{
  unsigned char  unk0x000[0x300]; /* 0x000 */
} PS_BlendRec, *PS_Blend;
typedef struct FT_MM_Var_  FT_MM_Var;
typedef struct GX_BlendRec_ *GX_Blend;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_FaceRec_
{
  unsigned char  unk0x000[0x2E0]; /* 0x000 */
  void* mm;                       /* 0x2E0 */
  unsigned char  unk0x2E8[0xE8];  /* 0x2E8 */
  GX_Blend blend;                 /* 0x3D0 */
  unsigned char  unk0x3D8[0xB8];  /* 0x3D8 */
} TT_FaceRec;
typedef struct CFF_VStoreRec_
{
  FT_UInt dataCount;             /* 0x000 */
  unsigned char  unk0x004[0x1C]; /* 0x004 */
} CFF_VStoreRec, *CFF_VStore;
typedef struct CFF_FontRec_* CFF_Font;
typedef struct CFF_BlendRec_
{
  unsigned char  unk0x000[0x1];  /* 0x000 */
  FT_Bool usedBV;                /* 0x001 */
  unsigned char  unk0x002[0x6];  /* 0x002 */
  CFF_Font font;                 /* 0x008 */
  unsigned char  unk0x010[0x4];  /* 0x010 */
  FT_UInt lenNDV;                /* 0x014 */
  unsigned char  unk0x018[0x18]; /* 0x018 */
} CFF_BlendRec, *CFF_Blend;
typedef struct CFF_SubFontRec_* CFF_SubFont;
typedef struct CFF_PrivateRec_
{
  unsigned char  unk0x000[0xD0]; /* 0x000 */
  FT_Pos standard_width;         /* 0x0D0 */
  FT_Pos standard_height;        /* 0x0D4 */
  unsigned char  unk0x0D8[0x90]; /* 0x0D8 */
  FT_UInt vsindex;               /* 0x168 */
  unsigned char  unk0x16C[0xC];  /* 0x16C */
} CFF_PrivateRec, *CFF_Private;
typedef struct CFF_SubFontRec_
{
  unsigned char  unk0x000[0xC0]; /* 0x000 */
  CFF_PrivateRec private_dict;   /* 0x0C0 */
  CFF_BlendRec blend;            /* 0x238 */
  FT_UInt lenNDV;                /* 0x268 */
  unsigned char  unk0x26C[0x4];  /* 0x26C */
  FT_Fixed* NDV;                 /* 0x270 */
  unsigned char  unk0x278[0x58]; /* 0x278 */
} CFF_SubFontRec;
typedef struct CFF_FontRec_
{
  unsigned char  unk0x000[0x10E8]; /* 0x000 */
  const void* cffload;             /* 0x10E8 */
  unsigned char  unk0x10F0[0x28];  /* 0x10F0 */
  CFF_VStoreRec vstore;            /* 0x1118 */
  unsigned char  unk0x1138[0x8];   /* 0x1138 */
} CFF_FontRec;
typedef struct PS_Builder_ PS_Builder;
struct PS_Builder_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  FT_Face face;                  /* 0x008 */
  unsigned char  unk0x010[0x60]; /* 0x010 */
};
typedef struct PS_Decoder_
{
  PS_Builder builder;             /* 0x000 */
  unsigned char  unk0x070[0x2B0]; /* 0x070 */
  CFF_Font cff;                   /* 0x320 */
  CFF_SubFont current_subfont;    /* 0x328 */
  unsigned char  unk0x330[0x98];  /* 0x330 */
  PS_Blend blend;                 /* 0x3C8 */
  unsigned char  unk0x3D0[0x10];  /* 0x3D0 */
} PS_Decoder;
typedef FT_Int32 CF2_F16Dot16;
typedef FT_Fast CF2_RenderingFlags;
typedef struct CF2_Matrix_
{
  CF2_F16Dot16 a;  /* 0x000 */
  CF2_F16Dot16 b;  /* 0x004 */
  CF2_F16Dot16 c;  /* 0x008 */
  CF2_F16Dot16 d;  /* 0x00C */
  CF2_F16Dot16 tx; /* 0x010 */
  CF2_F16Dot16 ty; /* 0x014 */
} CF2_Matrix;
typedef struct CF2_FontRec_ CF2_FontRec, *CF2_Font;
typedef FT_Error (*FT_Load_Private_Dict_Func)( CFF_Font font, CFF_SubFont subfont, FT_UInt lenNDV, FT_Fixed* NDV );
typedef FT_Bool (*FT_Blend_Check_Vector_Func)( CFF_Blend blend, FT_UInt vsindex, FT_UInt lenNDV, FT_Fixed* NDV );
typedef struct FT_Service_CFFLoadRec_ const * FT_Service_CFFLoad ;
struct FT_Service_CFFLoadRec_
{
  unsigned char  unk0x000[0x8];                  /* 0x000 */
  FT_Load_Private_Dict_Func load_private_dict;   /* 0x008 */
  unsigned char  unk0x010[0x8];                  /* 0x010 */
  FT_Blend_Check_Vector_Func blend_check_vector; /* 0x018 */
  unsigned char  unk0x020[0x8];                  /* 0x020 */
};
typedef struct CF2_BluesRec_
{
  unsigned char  unk0x000[0x150]; /* 0x000 */
} CF2_BluesRec, *CF2_Blues;
struct CF2_FontRec_
{
  unsigned char  unk0x000[0x8];             /* 0x000 */
  FT_Error error;                           /* 0x008 */
  FT_Bool isT1;                             /* 0x00C */
  unsigned char  unk0x00D[0x3];             /* 0x00D */
  CF2_RenderingFlags renderingFlags;        /* 0x010 */
  CF2_Matrix currentTransform;              /* 0x014 */
  CF2_Matrix innerTransform;                /* 0x02C */
  CF2_Matrix outerTransform;                /* 0x044 */
  CF2_F16Dot16 ppem;                        /* 0x05C */
  CFF_BlendRec blend;                       /* 0x060 */
  FT_UFast vsindex;                         /* 0x090 */
  FT_UFast lenNDV;                          /* 0x094 */
  FT_Fixed* NDV;                            /* 0x098 */
  FT_Fast unitsPerEm;                       /* 0x0A0 */
  CF2_F16Dot16 syntheticEmboldeningAmountX; /* 0x0A4 */
  CF2_F16Dot16 syntheticEmboldeningAmountY; /* 0x0A8 */
  unsigned char  unk0x0AC[0x44];            /* 0x0AC */
  PS_Decoder* decoder;                      /* 0x0F0 */
  CFF_SubFont lastSubfont;                  /* 0x0F8 */
  FT_Bool hinted;                           /* 0x100 */
  FT_Bool darkened;                         /* 0x101 */
  FT_Bool stemDarkened;                     /* 0x102 */
  unsigned char  unk0x103[0x1];             /* 0x103 */
  FT_Int darkenParams[8];                   /* 0x104 */
  CF2_F16Dot16 stdVW;                       /* 0x124 */
  CF2_F16Dot16 stdHW;                       /* 0x128 */
  CF2_F16Dot16 darkenX;                     /* 0x12C */
  CF2_F16Dot16 darkenY;                     /* 0x130 */
  FT_Bool reverseWinding;                   /* 0x134 */
  unsigned char  unk0x135[0x3];             /* 0x135 */
  CF2_BluesRec blues;                       /* 0x138 */
  FT_Service_CFFLoad cffload;               /* 0x288 */
};
typedef FT_Error (*FT_Get_Var_Blend_Func)( FT_Face face, FT_UInt *num_coords, FT_Fixed* *coords, FT_Fixed* *normalizedcoords, FT_MM_Var* *mm_var );
typedef struct FT_Service_MultiMastersRec_ const * FT_Service_MultiMasters ;
struct FT_Service_MultiMastersRec_
{
  unsigned char  unk0x000[0x40];       /* 0x000 */
  FT_Get_Var_Blend_Func get_var_blend; /* 0x040 */
  unsigned char  unk0x048[0x8];        /* 0x048 */
};

enum
{
  FT_Err_Ok = 0
};

// cf2_blues_init
void sub_00000001409F50D0(CF2_Blues blues, CF2_Font font);   // 0x00000001409F50D0
// cf2_computeDarkening
void sub_00000001409F58A0(CF2_F16Dot16 emRatio, CF2_F16Dot16 ppem, CF2_F16Dot16 stemWidth, CF2_F16Dot16* darkenAmount, CF2_F16Dot16 boldenAmount, FT_Bool stemDarkened, FT_Int* darkenParams);   // 0x00000001409F58A0

static CFF_SubFont cf2_getSubfont(PS_Decoder* decoder)
{

  return decoder->current_subfont;
}

static CFF_VStore cf2_getVStore(PS_Decoder* decoder)
{

  return &decoder->cff->vstore;
}

static FT_Error cf2_getNormalizedVector(PS_Decoder* decoder, CF2_UInt *len, FT_Fixed* *vec)
{
  TT_Face                  face;
  FT_Service_MultiMasters  mm;

  face = (TT_Face)decoder->builder.face;
  mm   = (FT_Service_MultiMasters)face->mm;

  return mm->get_var_blend( FT_FACE( face ), len, NULL, vec, NULL );
}

static CF2_Fixed cf2_getPpemY(PS_Decoder* decoder)
{
  FT_ASSERT( decoder                     &&
             decoder->builder.face       &&
             decoder->builder.face->size );

  /*
   * Note that `y_ppem' can be zero if there wasn't a call to
   * `FT_Set_Char_Size' or something similar.  However, this isn't a
   * problem since we come to this place in the code only if
   * FT_LOAD_NO_SCALE is set (the other case gets caught by
   * `cf2_checkTransform').  The ppem value is needed to compute the stem
   * darkening, which is disabled for getting the unscaled outline.
   *
   */
  return cf2_intToFixed(
           decoder->builder.face->size->metrics.y_ppem );
}

static CF2_Fixed cf2_getStdVW(PS_Decoder* decoder)
{

  return cf2_intToFixed(
           decoder->current_subfont->private_dict.standard_height );
}

static __forceinline FT_Long FT_DivFix(FT_Long a_, FT_Long b_)
{
    FT_Int s = 1;
    FT_UInt64 a, b, q;
    FT_Long q_;
    a = (FT_UInt64)a_;
    b = (FT_UInt64)b_;
    do { if ( a_ < 0 ) { a = 0U - (a); s = -s; } } while ( 0 );
    do { if ( b_ < 0 ) { b = 0U - (b); s = -s; } } while ( 0 );
    q = b > 0 ? ( ( a << 16 ) + ( b >> 1 ) ) / b
              : 0x7FFFFFFFUL;
    q_ = (FT_Long)q;
    return s < 0 ? (FT_Long)( (FT_ULong)0 - (FT_ULong)(q_) ) : q_;
  }

static CF2_Fixed cf2_getStdHW(PS_Decoder* decoder)
{

  return cf2_intToFixed(
           decoder->current_subfont->private_dict.standard_width );
}

// 0x00000001409F5ED0
void sub_00000001409F5ED0(CF2_Font font, const CF2_Matrix* transform)
{
  /* pointer to parsed font object */
  PS_Decoder*  decoder = font->decoder;

  FT_Bool  needExtraSetup = FALSE;

  CFF_VStoreRec*  vstore;
  FT_Bool         hasVariations = FALSE;

  /* character space units */
  CF2_Fixed  boldenX = font->syntheticEmboldeningAmountX;
  CF2_Fixed  boldenY = font->syntheticEmboldeningAmountY;

  CFF_SubFont  subFont;
  CF2_Fixed    ppem;

  CF2_UInt   lenNormalizedV = 0;
  FT_Fixed*  normalizedV    = NULL;

  /* clear previous error */
  font->error = FT_Err_Ok;

  /* if a CID fontDict has changed, we need to recompute some cached */
  /* data                                                            */
  subFont = cf2_getSubfont( decoder );
  if ( font->lastSubfont != subFont )
  {
    font->lastSubfont = subFont;
    needExtraSetup    = TRUE;
  }

  if ( !font->isT1 )
  {
    FT_Service_CFFLoad  cffload = (FT_Service_CFFLoad)font->cffload;

    /* check for variation vectors */
    vstore        = cf2_getVStore( decoder );
    hasVariations = ( vstore->dataCount != 0 );

    if ( hasVariations )
    {
      /* check whether Private DICT in this subfont needs to be reparsed */
      font->error = cf2_getNormalizedVector( decoder,
                                             &lenNormalizedV,
                                             &normalizedV );
      if ( font->error )
        return;

      if ( cffload->blend_check_vector( &subFont->blend,
                                        subFont->private_dict.vsindex,
                                        lenNormalizedV,
                                        normalizedV ) )
      {
        /* blend has changed, reparse */
        cffload->load_private_dict( decoder->cff,
                                    subFont,
                                    lenNormalizedV,
                                    normalizedV );
        needExtraSetup = TRUE;
      }

      /* copy from subfont */
      font->blend.font = subFont->blend.font;

      /* clear state of charstring blend */
      font->blend.usedBV = FALSE;

      /* initialize value for charstring */
      font->vsindex = subFont->private_dict.vsindex;

      /* store vector inputs for blends in charstring */
      font->lenNDV = lenNormalizedV;
      font->NDV    = normalizedV;
    }
  }

  /* if ppem has changed, we need to recompute some cached data         */
  /* note: because of CID font matrix concatenation, ppem and transform */
  /*       do not necessarily track.                                    */
  ppem = cf2_getPpemY( decoder );
  if ( font->ppem != ppem )
  {
    font->ppem     = ppem;
    needExtraSetup = TRUE;
  }

  /* copy hinted flag on each call */
  font->hinted = (FT_Bool)( font->renderingFlags & CF2_FlagsHinted );

  /* determine if transform has changed;       */
  /* include Fontmatrix but ignore translation */
  if ( ft_memcmp( transform,
                  &font->currentTransform,
                  4 * sizeof ( CF2_Fixed ) ) != 0 )
  {
    /* save `key' information for `cache of one' matrix data; */
    /* save client transform, without the translation         */
    font->currentTransform    = *transform;
    font->currentTransform.tx =
    font->currentTransform.ty = cf2_intToFixed( 0 );

    /* TODO: FreeType transform is simple scalar; for now, use identity */
    /*       for outer                                                  */
    font->innerTransform   = *transform;
    font->outerTransform.a =
    font->outerTransform.d = cf2_intToFixed( 1 );
    font->outerTransform.b =
    font->outerTransform.c = cf2_intToFixed( 0 );

    needExtraSetup = TRUE;
  }

  /*
   * font->darkened is set to true if there is a stem darkening request or
   * the font is synthetic emboldened.
   * font->darkened controls whether to adjust blue zones, winding order,
   * and hinting.
   *
   */
  if ( font->stemDarkened != ( font->renderingFlags & CF2_FlagsDarkened ) )
  {
    font->stemDarkened =
      (FT_Bool)( font->renderingFlags & CF2_FlagsDarkened );

    /* blue zones depend on darkened flag */
    needExtraSetup = TRUE;
  }

  /* recompute variables that are dependent on transform or FontDict or */
  /* darken flag                                                        */
  if ( needExtraSetup )
  {
    /* StdVW is found in the private dictionary;                       */
    /* recompute darkening amounts whenever private dictionary or      */
    /* transform change                                                */
    /* Note: a rendering flag turns darkening on or off, so we want to */
    /*       store the `on' amounts;                                   */
    /*       darkening amount is computed in character space           */
    /* TODO: testing size-dependent darkening here;                    */
    /*       what to do for rotations?                                 */

    CF2_Fixed  emRatio;
    CF2_Fixed  stdHW;
    CF2_Int    unitsPerEm = font->unitsPerEm;

    if ( unitsPerEm == 0 )
      unitsPerEm = 1000;

    ppem = FT_MAX( cf2_intToFixed( 4 ),
                   font->ppem ); /* use minimum ppem of 4 */

    /* Freetype does not preserve the fontMatrix when parsing; use */
    /* unitsPerEm instead.                                         */
    /* TODO: check precision of this                               */
    emRatio     = cf2_intToFixed( 1000 ) / unitsPerEm;
    font->stdVW = cf2_getStdVW( decoder );

    if ( font->stdVW <= 0 )
      font->stdVW = FT_DivFix( cf2_intToFixed( 75 ), emRatio );

    if ( boldenX > 0 )
    {
      /* Ensure that boldenX is at least 1 pixel for synthetic bold font */
      /* (similar to what Avalon does)                                   */
      boldenX = FT_MAX( boldenX,
                        FT_DivFix( cf2_intToFixed( unitsPerEm ), ppem ) );

      /* Synthetic emboldening adds at least 1 pixel to darkenX, while */
      /* stem darkening adds at most half pixel.  Since the purpose of */
      /* stem darkening (readability at small sizes) is met with       */
      /* synthetic emboldening, no need to add stem darkening for a    */
      /* synthetic bold font.                                          */
      sub_00000001409F58A0( emRatio,
                            ppem,
                            font->stdVW,
                            &font->darkenX,
                            boldenX,
                            FALSE,
                            font->darkenParams );
    }
    else
      sub_00000001409F58A0( emRatio,
                            ppem,
                            font->stdVW,
                            &font->darkenX,
                            0,
                            font->stemDarkened,
                            font->darkenParams );

    /* set the default stem width, because it must be the same for all */
    /* family members;                                                 */
    /* choose a constant for StdHW that depends on font contrast       */
    stdHW = cf2_getStdHW( decoder );

    if ( stdHW > 0 && font->stdVW > MUL_INT32( 2, stdHW ) )
      font->stdHW = FT_DivFix( cf2_intToFixed( 75 ), emRatio );
    else
    {
      /* low contrast font gets less hstem darkening */
      font->stdHW = FT_DivFix( cf2_intToFixed( 110 ), emRatio );
    }

    sub_00000001409F58A0( emRatio,
                          ppem,
                          font->stdHW,
                          &font->darkenY,
                          boldenY,
                          font->stemDarkened,
                          font->darkenParams );

    if ( font->darkenX != 0 || font->darkenY != 0 )
      font->darkened = TRUE;
    else
      font->darkened = FALSE;

    font->reverseWinding = FALSE; /* initial expectation is CCW */

    /* compute blue zones for this instance */
    sub_00000001409F50D0( &font->blues, font );

  } /* needExtraSetup */
}
