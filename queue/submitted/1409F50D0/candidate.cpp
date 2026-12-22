// cf2_blues_init from the published source of FreeType 2.9.1 (src/psaux/psblues.c, src/base/ftcalc.c, src/psaux/psft.c, src/raster/ftmisc.h),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2009-2014 Adobe Systems Incorporated.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2013-2014 Adobe Systems Incorporated.
// Copyright 2005-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

#define CF2_Fixed  CF2_F16Dot16
#define ft_memset   memset
#define FT_MEM_SET( dest, byte, count )               \
          ft_memset( dest, byte, (FT_Offset)(count) )
#define FT_MEM_ZERO( dest, count )  FT_MEM_SET( dest, 0, count )
#define FT_ZERO( p )  FT_MEM_ZERO( p, sizeof ( *(p) ) )
#define cf2_intToFixed( i )                                              \
          ( (CF2_Fixed)( (FT_UInt32)(i) << 16 ) )
#define CF2_Int   FT_Fast
#define cf2_blueToFixed( x )  cf2_intToFixed( x )
#define CF2_FIXED_EPSILON  ( (CF2_Fixed)0x0001 )
#define cf2_fixedRound( x )                                              \
          ( (CF2_Fixed)( ( (FT_UInt32)(x) + 0x8000U ) & 0xFFFF0000UL ) )
#define cf2_doubleToFixed( f )                                           \
          ( (CF2_Fixed)( (f) * 65536.0 + 0.5 ) )
#define CF2_MIN_COUNTER  cf2_doubleToFixed( 0.5 )
#define TRUE   1
#define SUB_INT32( a, b )                               \
          (FT_Int32)( (FT_UInt32)(a) - (FT_UInt32)(b) )
#define FALSE  0
#define CF2_FIXED_MAX      ( (CF2_Fixed)0x7FFFFFFFL )
#define NEG_INT32( a )                                  \
          (FT_Int32)( (FT_UInt32)0 - (FT_UInt32)(a) )
#define cf2_fixedAbs( x )                                                \
          ( (x) < 0 ? NEG_INT32( x ) : (x) )

enum
{
  CF2_GhostBottom = 1,
  CF2_GhostTop = 2,
  CF2_Locked = 0x10,
  CF2_Synthetic = 0x20,
  CF2_MAX_OTHERBLUES = 5,
  CF2_MAX_BLUES = 7
};

typedef unsigned __int64 size_t;
typedef signed int FT_Int32;
typedef unsigned int FT_UInt32;
typedef int FT_Fast;
typedef unsigned int FT_UFast;
typedef __int64 FT_Int64;
typedef unsigned __int64 FT_UInt64;
typedef signed long FT_Pos;
typedef unsigned char FT_Bool;
typedef unsigned char FT_Byte;
typedef signed int FT_Int;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_Fixed;
typedef size_t FT_Offset;
typedef struct CFF_SubFontRec_* CFF_SubFont;
typedef struct CFF_PrivateRec_
{
  FT_Byte num_blue_values;        /* 0x000 */
  FT_Byte num_other_blues;        /* 0x001 */
  FT_Byte num_family_blues;       /* 0x002 */
  FT_Byte num_family_other_blues; /* 0x003 */
  FT_Pos blue_values[14];         /* 0x004 */
  FT_Pos other_blues[10];         /* 0x03C */
  FT_Pos family_blues[14];        /* 0x064 */
  FT_Pos family_other_blues[10];  /* 0x09C */
  FT_Fixed blue_scale;            /* 0x0C4 */
  FT_Pos blue_shift;              /* 0x0C8 */
  FT_Pos blue_fuzz;               /* 0x0CC */
  unsigned char  unk0x0D0[0x80];  /* 0x0D0 */
  FT_Int language_group;          /* 0x150 */
  unsigned char  unk0x154[0x24];  /* 0x154 */
} CFF_PrivateRec, *CFF_Private;
typedef struct CFF_SubFontRec_
{
  unsigned char  unk0x000[0xC0]; /* 0x000 */
  CFF_PrivateRec private_dict;   /* 0x0C0 */
  unsigned char  unk0x238[0x98]; /* 0x238 */
} CFF_SubFontRec;
typedef struct PS_Decoder_Zone_  PS_Decoder_Zone;
typedef struct PS_Decoder_
{
  unsigned char  unk0x000[0x2D8]; /* 0x000 */
  PS_Decoder_Zone* zone;          /* 0x2D8 */
  unsigned char  unk0x2E0[0x48];  /* 0x2E0 */
  CFF_SubFont current_subfont;    /* 0x328 */
  unsigned char  unk0x330[0xB0];  /* 0x330 */
} PS_Decoder;
typedef FT_Int32 CF2_F16Dot16;
typedef struct CF2_Matrix_
{
  unsigned char  unk0x000[0xC]; /* 0x000 */
  CF2_F16Dot16 d;               /* 0x00C */
  unsigned char  unk0x010[0x8]; /* 0x010 */
} CF2_Matrix;
typedef struct CF2_FontRec_ CF2_FontRec, *CF2_Font;
typedef struct CF2_HintRec_ CF2_HintRec, *CF2_Hint;
enum
{
  CF2_ICF_Top = ( (CF2_F16Dot16)( (FT_UInt32)(880) << 16 ) ),
  CF2_ICF_Bottom = ( (CF2_F16Dot16)( (FT_UInt32)(-120) << 16 ) )
};
struct CF2_HintRec_
{
  FT_UFast flags;               /* 0x000 */
  unsigned char  unk0x004[0xC]; /* 0x004 */
  CF2_F16Dot16 csCoord;         /* 0x010 */
  CF2_F16Dot16 dsCoord;         /* 0x014 */
  CF2_F16Dot16 scale;           /* 0x018 */
  unsigned char  unk0x01C[0x4]; /* 0x01C */
};
typedef struct CF2_BlueRec_
{
  CF2_F16Dot16 csBottomEdge;    /* 0x000 */
  CF2_F16Dot16 csTopEdge;       /* 0x004 */
  CF2_F16Dot16 csFlatEdge;      /* 0x008 */
  CF2_F16Dot16 dsFlatEdge;      /* 0x00C */
  FT_Bool bottomZone;           /* 0x010 */
  unsigned char  unk0x011[0x3]; /* 0x011 */
} CF2_BlueRec;
typedef struct CF2_BluesRec_
{
  CF2_F16Dot16 scale;                              /* 0x000 */
  FT_UFast count;                                  /* 0x004 */
  FT_Bool suppressOvershoot;                       /* 0x008 */
  FT_Bool doEmBoxHints;                            /* 0x009 */
  unsigned char  unk0x00A[0x2];                    /* 0x00A */
  CF2_F16Dot16 blueScale;                          /* 0x00C */
  CF2_F16Dot16 blueShift;                          /* 0x010 */
  CF2_F16Dot16 blueFuzz;                           /* 0x014 */
  CF2_F16Dot16 boost;                              /* 0x018 */
  unsigned char  unk0x01C[0x4];                    /* 0x01C */
  CF2_HintRec emBoxTopEdge;                        /* 0x020 */
  CF2_HintRec emBoxBottomEdge;                     /* 0x040 */
  CF2_BlueRec zone[CF2_MAX_BLUES + CF2_MAX_OTHERBLUES]; /* 0x060 */
} CF2_BluesRec, *CF2_Blues;
struct CF2_FontRec_
{
  unsigned char  unk0x000[0x2C];  /* 0x000 */
  CF2_Matrix innerTransform;      /* 0x02C */
  unsigned char  unk0x044[0xAC];  /* 0x044 */
  PS_Decoder* decoder;            /* 0x0F0 */
  unsigned char  unk0x0F8[0xA];   /* 0x0F8 */
  FT_Bool stemDarkened;           /* 0x102 */
  unsigned char  unk0x103[0x2D];  /* 0x103 */
  CF2_F16Dot16 darkenY;           /* 0x130 */
  unsigned char  unk0x134[0x15C]; /* 0x134 */
};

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

static void cf2_getBlueMetrics(PS_Decoder* decoder, CF2_Fixed* blueScale, CF2_Fixed* blueShift, CF2_Fixed* blueFuzz)
{

  *blueScale = FT_DivFix(
                 decoder->current_subfont->private_dict.blue_scale,
                 cf2_intToFixed( 1000 ) );
  *blueShift = cf2_intToFixed(
                 decoder->current_subfont->private_dict.blue_shift );
  *blueFuzz  = cf2_intToFixed(
                 decoder->current_subfont->private_dict.blue_fuzz );
}

static void cf2_getBlueValues(PS_Decoder* decoder, size_t* count, FT_Pos* *data)
{

  *count = decoder->current_subfont->private_dict.num_blue_values;
  *data  = (FT_Pos*)
             &decoder->current_subfont->private_dict.blue_values;
}

static void cf2_getOtherBlues(PS_Decoder* decoder, size_t* count, FT_Pos* *data)
{

  *count = decoder->current_subfont->private_dict.num_other_blues;
  *data  = (FT_Pos*)
             &decoder->current_subfont->private_dict.other_blues;
}

static void cf2_getFamilyBlues(PS_Decoder* decoder, size_t* count, FT_Pos* *data)
{

  *count = decoder->current_subfont->private_dict.num_family_blues;
  *data  = (FT_Pos*)
             &decoder->current_subfont->private_dict.family_blues;
}

static void cf2_getFamilyOtherBlues(PS_Decoder* decoder, size_t* count, FT_Pos* *data)
{

  *count = decoder->current_subfont->private_dict.num_family_other_blues;
  *data  = (FT_Pos*)
             &decoder->current_subfont->private_dict.family_other_blues;
}

static CF2_Int cf2_getLanguageGroup(PS_Decoder* decoder)
{

  return decoder->current_subfont->private_dict.language_group;
}

static __forceinline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{
    FT_Int64 ab = (FT_Int64)a_ * (FT_Int64)b_;
    return (FT_Long)( ( ab + 0x8000L - ( ab < 0 ) ) >> 16 );
  }

static __forceinline FT_Long FT_MulDiv(FT_Long a_, FT_Long b_, FT_Long c_)
{
    FT_Int s = 1;
    FT_UInt64 a, b, c, d;
    FT_Long d_;
    a = (FT_UInt64)a_;
    b = (FT_UInt64)b_;
    c = (FT_UInt64)c_;
    do { if ( a_ < 0 ) { a = 0U - (a); s = -s; } } while ( 0 );
    do { if ( b_ < 0 ) { b = 0U - (b); s = -s; } } while ( 0 );
    do { if ( c_ < 0 ) { c = 0U - (c); s = -s; } } while ( 0 );
    d = c > 0 ? ( a * b + ( c >> 1 ) ) / c
              : 0x7FFFFFFFUL;
    d_ = (FT_Long)d;
    return s < 0 ? (FT_Long)( (FT_ULong)0 - (FT_ULong)(d_) ) : d_;
  }

// 0x00000001409F50D0
void sub_00000001409F50D0(CF2_Blues blues, CF2_Font font)
{
  /* pointer to parsed font object */
  PS_Decoder*  decoder = font->decoder;

  CF2_Fixed  zoneHeight;
  CF2_Fixed  maxZoneHeight = 0;
  CF2_Fixed  csUnitsPerPixel;

  size_t  numBlueValues;
  size_t  numOtherBlues;
  size_t  numFamilyBlues;
  size_t  numFamilyOtherBlues;

  FT_Pos*  blueValues;
  FT_Pos*  otherBlues;
  FT_Pos*  familyBlues;
  FT_Pos*  familyOtherBlues;

  size_t     i;
  CF2_Fixed  emBoxBottom, emBoxTop;

  FT_ZERO( blues );
  blues->scale = font->innerTransform.d;

  cf2_getBlueMetrics( decoder,
                      &blues->blueScale,
                      &blues->blueShift,
                      &blues->blueFuzz );

  cf2_getBlueValues( decoder, &numBlueValues, &blueValues );
  cf2_getOtherBlues( decoder, &numOtherBlues, &otherBlues );
  cf2_getFamilyBlues( decoder, &numFamilyBlues, &familyBlues );
  cf2_getFamilyOtherBlues( decoder, &numFamilyOtherBlues, &familyOtherBlues );

  /*
   * synthetic em box hint heuristic
   *
   * Apply this when ideographic dictionary (LanguageGroup 1) has no
   * real alignment zones.  Adobe tools generate dummy zones at -250 and
   * 1100 for a 1000 unit em.  Fonts with ICF-based alignment zones
   * should not enable the heuristic.  When the heuristic is enabled,
   * the font's blue zones are ignored.
   *
   */

  /* get em box from OS/2 typoAscender/Descender                      */
  /* TODO: FreeType does not parse these metrics.  Skip them for now. */
  {
    emBoxBottom = CF2_ICF_Bottom;
    emBoxTop    = CF2_ICF_Top;
  }

  if ( cf2_getLanguageGroup( decoder ) == 1                   &&
       ( numBlueValues == 0                                 ||
         ( numBlueValues == 4                             &&
           cf2_blueToFixed( blueValues[0] ) < emBoxBottom &&
           cf2_blueToFixed( blueValues[1] ) < emBoxBottom &&
           cf2_blueToFixed( blueValues[2] ) > emBoxTop    &&
           cf2_blueToFixed( blueValues[3] ) > emBoxTop    ) ) )
  {
    /*
     * Construct hint edges suitable for synthetic ghost hints at top
     * and bottom of em box.  +-CF2_MIN_COUNTER allows for unhinted
     * features above or below the last hinted edge.  This also gives a
     * net 1 pixel boost to the height of ideographic glyphs.
     *
     * Note: Adjust synthetic hints outward by epsilon (0x.0001) to
     *       avoid interference.  E.g., some fonts have real hints at
     *       880 and -120.
     */

    blues->emBoxBottomEdge.csCoord = emBoxBottom - CF2_FIXED_EPSILON;
    blues->emBoxBottomEdge.dsCoord = cf2_fixedRound(
                                       FT_MulFix(
                                         blues->emBoxBottomEdge.csCoord,
                                         blues->scale ) ) -
                                     CF2_MIN_COUNTER;
    blues->emBoxBottomEdge.scale   = blues->scale;
    blues->emBoxBottomEdge.flags   = CF2_GhostBottom |
                                     CF2_Locked |
                                     CF2_Synthetic;

    blues->emBoxTopEdge.csCoord = emBoxTop + CF2_FIXED_EPSILON +
                                  2 * font->darkenY;
    blues->emBoxTopEdge.dsCoord = cf2_fixedRound(
                                    FT_MulFix(
                                      blues->emBoxTopEdge.csCoord,
                                      blues->scale ) ) +
                                  CF2_MIN_COUNTER;
    blues->emBoxTopEdge.scale   = blues->scale;
    blues->emBoxTopEdge.flags   = CF2_GhostTop |
                                  CF2_Locked |
                                  CF2_Synthetic;

    blues->doEmBoxHints = TRUE;    /* enable the heuristic */

    return;
  }

  /* copy `BlueValues' and `OtherBlues' to a combined array of top and */
  /* bottom zones                                                      */
  for ( i = 0; i < numBlueValues; i += 2 )
  {
    blues->zone[blues->count].csBottomEdge =
      cf2_blueToFixed( blueValues[i] );
    blues->zone[blues->count].csTopEdge =
      cf2_blueToFixed( blueValues[i + 1] );

    zoneHeight = SUB_INT32( blues->zone[blues->count].csTopEdge,
                            blues->zone[blues->count].csBottomEdge );

    if ( zoneHeight < 0 )
    {
      continue;   /* reject this zone */
    }

    if ( zoneHeight > maxZoneHeight )
    {
      /* take maximum before darkening adjustment      */
      /* so overshoot suppression point doesn't change */
      maxZoneHeight = zoneHeight;
    }

    /* adjust both edges of top zone upward by twice darkening amount */
    if ( i != 0 )
    {
      blues->zone[blues->count].csTopEdge    += 2 * font->darkenY;
      blues->zone[blues->count].csBottomEdge += 2 * font->darkenY;
    }

    /* first `BlueValue' is bottom zone; others are top */
    if ( i == 0 )
    {
      blues->zone[blues->count].bottomZone =
        TRUE;
      blues->zone[blues->count].csFlatEdge =
        blues->zone[blues->count].csTopEdge;
    }
    else
    {
      blues->zone[blues->count].bottomZone =
        FALSE;
      blues->zone[blues->count].csFlatEdge =
        blues->zone[blues->count].csBottomEdge;
    }

    blues->count += 1;
  }

  for ( i = 0; i < numOtherBlues; i += 2 )
  {
    blues->zone[blues->count].csBottomEdge =
      cf2_blueToFixed( otherBlues[i] );
    blues->zone[blues->count].csTopEdge =
      cf2_blueToFixed( otherBlues[i + 1] );

    zoneHeight = SUB_INT32( blues->zone[blues->count].csTopEdge,
                            blues->zone[blues->count].csBottomEdge );

    if ( zoneHeight < 0 )
    {
      continue;   /* reject this zone */
    }

    if ( zoneHeight > maxZoneHeight )
    {
      /* take maximum before darkening adjustment      */
      /* so overshoot suppression point doesn't change */
      maxZoneHeight = zoneHeight;
    }

    /* Note: bottom zones are not adjusted for darkening amount */

    /* all OtherBlues are bottom zone */
    blues->zone[blues->count].bottomZone =
      TRUE;
    blues->zone[blues->count].csFlatEdge =
      blues->zone[blues->count].csTopEdge;

    blues->count += 1;
  }

  /* Adjust for FamilyBlues */

  /* Search for the nearest flat edge in `FamilyBlues' or                */
  /* `FamilyOtherBlues'.  According to the Black Book, any matching edge */
  /* must be within one device pixel                                     */

  csUnitsPerPixel = FT_DivFix( cf2_intToFixed( 1 ), blues->scale );

  /* loop on all zones in this font */
  for ( i = 0; i < blues->count; i++ )
  {
    size_t     j;
    CF2_Fixed  minDiff;
    CF2_Fixed  flatFamilyEdge, diff;
    /* value for this font */
    CF2_Fixed  flatEdge = blues->zone[i].csFlatEdge;

    if ( blues->zone[i].bottomZone )
    {
      /* In a bottom zone, the top edge is the flat edge.             */
      /* Search `FamilyOtherBlues' for bottom zones; look for closest */
      /* Family edge that is within the one pixel threshold.          */

      minDiff = CF2_FIXED_MAX;

      for ( j = 0; j < numFamilyOtherBlues; j += 2 )
      {
        /* top edge */
        flatFamilyEdge = cf2_blueToFixed( familyOtherBlues[j + 1] );

        diff = cf2_fixedAbs( SUB_INT32( flatEdge, flatFamilyEdge ) );

        if ( diff < minDiff && diff < csUnitsPerPixel )
        {
          blues->zone[i].csFlatEdge = flatFamilyEdge;
          minDiff                   = diff;

          if ( diff == 0 )
            break;
        }
      }

      /* check the first member of FamilyBlues, which is a bottom zone */
      if ( numFamilyBlues >= 2 )
      {
        /* top edge */
        flatFamilyEdge = cf2_blueToFixed( familyBlues[1] );

        diff = cf2_fixedAbs( SUB_INT32( flatEdge, flatFamilyEdge ) );

        if ( diff < minDiff && diff < csUnitsPerPixel )
          blues->zone[i].csFlatEdge = flatFamilyEdge;
      }
    }
    else
    {
      /* In a top zone, the bottom edge is the flat edge.                */
      /* Search `FamilyBlues' for top zones; skip first zone, which is a */
      /* bottom zone; look for closest Family edge that is within the    */
      /* one pixel threshold                                             */

      minDiff = CF2_FIXED_MAX;

      for ( j = 2; j < numFamilyBlues; j += 2 )
      {
        /* bottom edge */
        flatFamilyEdge = cf2_blueToFixed( familyBlues[j] );

        /* adjust edges of top zone upward by twice darkening amount */
        flatFamilyEdge += 2 * font->darkenY;      /* bottom edge */

        diff = cf2_fixedAbs( SUB_INT32( flatEdge, flatFamilyEdge ) );

        if ( diff < minDiff && diff < csUnitsPerPixel )
        {
          blues->zone[i].csFlatEdge = flatFamilyEdge;
          minDiff                   = diff;

          if ( diff == 0 )
            break;
        }
      }
    }
  }

  /* TODO: enforce separation of zones, including BlueFuzz */

  /* Adjust BlueScale; similar to AdjustBlueScale() in coretype */
  /* `bcsetup.c'.                                               */

  if ( maxZoneHeight > 0 )
  {
    if ( blues->blueScale > FT_DivFix( cf2_intToFixed( 1 ),
                                       maxZoneHeight ) )
    {
      /* clamp at maximum scale */
      blues->blueScale = FT_DivFix( cf2_intToFixed( 1 ),
                                    maxZoneHeight );
    }

    /*
     * TODO: Revisit the bug fix for 613448.  The minimum scale
     *       requirement catches a number of library fonts.  For
     *       example, with default BlueScale (.039625) and 0.4 minimum,
     *       the test below catches any font with maxZoneHeight < 10.1.
     *       There are library fonts ranging from 2 to 10 that get
     *       caught, including e.g., Eurostile LT Std Medium with
     *       maxZoneHeight of 6.
     *
     */

  }

  /*
   * Suppress overshoot and boost blue zones at small sizes.  Boost
   * amount varies linearly from 0.5 pixel near 0 to 0 pixel at
   * blueScale cutoff.
   * Note: This boost amount is different from the coretype heuristic.
   *
   */

  if ( blues->scale < blues->blueScale )
  {
    blues->suppressOvershoot = TRUE;

    /* Change rounding threshold for `dsFlatEdge'.                    */
    /* Note: constant changed from 0.5 to 0.6 to avoid a problem with */
    /*       10ppem Arial                                             */

    blues->boost = cf2_doubleToFixed( .6 ) -
                     FT_MulDiv( cf2_doubleToFixed ( .6 ),
                                blues->scale,
                                blues->blueScale );
    if ( blues->boost > 0x7FFF )
    {
      /* boost must remain less than 0.5, or baseline could go negative */
      blues->boost = 0x7FFF;
    }
  }

  /* boost and darkening have similar effects; don't do both */
  if ( font->stemDarkened )
    blues->boost = 0;

  /* set device space alignment for each zone;    */
  /* apply boost amount before rounding flat edge */

  for ( i = 0; i < blues->count; i++ )
  {
    if ( blues->zone[i].bottomZone )
      blues->zone[i].dsFlatEdge = cf2_fixedRound(
                                    FT_MulFix(
                                      blues->zone[i].csFlatEdge,
                                      blues->scale ) -
                                    blues->boost );
    else
      blues->zone[i].dsFlatEdge = cf2_fixedRound(
                                    FT_MulFix(
                                      blues->zone[i].csFlatEdge,
                                      blues->scale ) +
                                    blues->boost );
  }
}
