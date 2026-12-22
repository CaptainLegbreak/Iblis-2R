// psh_blues_scale_zones from the published source of FreeType 2.9.1 (src/pshinter/pshglob.c, src/base/ftcalc.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2001-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define NULL  0
#define FT_BOOL( x )  ( (FT_Bool)( x ) )
#define FT_TYPEOF( type )
#define FT_PIX_FLOOR( x )     ( (x) & ~FT_TYPEOF( x )63 )
#define FT_PIX_ROUND( x )     FT_PIX_FLOOR( (x) + 32 )

typedef __int64 FT_Int64;
typedef signed long FT_Pos;
typedef unsigned char FT_Bool;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef signed long FT_Fixed;
typedef struct PSH_Blue_ZoneRec_
{
  FT_Int org_ref;    /* 0x000 */
  FT_Int org_delta;  /* 0x004 */
  FT_Int org_top;    /* 0x008 */
  FT_Int org_bottom; /* 0x00C */
  FT_Pos cur_ref;    /* 0x010 */
  FT_Pos cur_delta;  /* 0x014 */
  FT_Pos cur_bottom; /* 0x018 */
  FT_Pos cur_top;    /* 0x01C */
} PSH_Blue_ZoneRec, *PSH_Blue_Zone;
typedef struct PSH_Blue_TableRec_
{
  FT_UInt count;              /* 0x000 */
  PSH_Blue_ZoneRec zones[16]; /* 0x004 */
} PSH_Blue_TableRec, *PSH_Blue_Table;
typedef struct PSH_BluesRec_
{
  PSH_Blue_TableRec normal_top;    /* 0x000 */
  PSH_Blue_TableRec normal_bottom; /* 0x204 */
  PSH_Blue_TableRec family_top;    /* 0x408 */
  PSH_Blue_TableRec family_bottom; /* 0x60C */
  FT_Fixed blue_scale;             /* 0x810 */
  FT_Int blue_shift;               /* 0x814 */
  FT_Int blue_threshold;           /* 0x818 */
  unsigned char  unk0x81C[0x4];    /* 0x81C */
  FT_Bool no_overshoots;           /* 0x820 */
  unsigned char  unk0x821[0x3];    /* 0x821 */
} PSH_BluesRec, *PSH_Blues;

static __forceinline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{
    FT_Int64 ab = (FT_Int64)a_ * (FT_Int64)b_;
    return (FT_Long)( ( ab + 0x8000L - ( ab < 0 ) ) >> 16 );
  }

// 0x0000000140A01AD0
void sub_0000000140A01AD0(PSH_Blues blues, FT_Fixed scale, FT_Pos delta)
{
  FT_UInt         count;
  FT_UInt         num;
  PSH_Blue_Table  table = NULL;

  /*                                                        */
  /* Determine whether we need to suppress overshoots or    */
  /* not.  We simply need to compare the vertical scale     */
  /* parameter to the raw bluescale value.  Here is why:    */
  /*                                                        */
  /*   We need to suppress overshoots for all pointsizes.   */
  /*   At 300dpi that satisfies:                            */
  /*                                                        */
  /*      pointsize < 240*bluescale + 0.49                  */
  /*                                                        */
  /*   This corresponds to:                                 */
  /*                                                        */
  /*      pixelsize < 1000*bluescale + 49/24                */
  /*                                                        */
  /*      scale*EM_Size < 1000*bluescale + 49/24            */
  /*                                                        */
  /*   However, for normal Type 1 fonts, EM_Size is 1000!   */
  /*   We thus only check:                                  */
  /*                                                        */
  /*      scale < bluescale + 49/24000                      */
  /*                                                        */
  /*   which we shorten to                                  */
  /*                                                        */
  /*      "scale < bluescale"                               */
  /*                                                        */
  /* Note that `blue_scale' is stored 1000 times its real   */
  /* value, and that `scale' converts from font units to    */
  /* fractional pixels.                                     */
  /*                                                        */

  /* 1000 / 64 = 125 / 8 */
  if ( scale >= 0x20C49BAL )
    blues->no_overshoots = FT_BOOL( scale < blues->blue_scale * 8 / 125 );
  else
    blues->no_overshoots = FT_BOOL( scale * 125 < blues->blue_scale * 8 );

  /*                                                        */
  /*  The blue threshold is the font units distance under   */
  /*  which overshoots are suppressed due to the BlueShift  */
  /*  even if the scale is greater than BlueScale.          */
  /*                                                        */
  /*  It is the smallest distance such that                 */
  /*                                                        */
  /*    dist <= BlueShift && dist*scale <= 0.5 pixels       */
  /*                                                        */
  {
    FT_Int  threshold = blues->blue_shift;

    while ( threshold > 0 && FT_MulFix( threshold, scale ) > 32 )
      threshold--;

    blues->blue_threshold = threshold;
  }

  for ( num = 0; num < 4; num++ )
  {
    PSH_Blue_Zone  zone;

    switch ( num )
    {
    case 0:
      table = &blues->normal_top;
      break;
    case 1:
      table = &blues->normal_bottom;
      break;
    case 2:
      table = &blues->family_top;
      break;
    default:
      table = &blues->family_bottom;
      break;
    }

    zone  = table->zones;
    count = table->count;
    for ( ; count > 0; count--, zone++ )
    {
      zone->cur_top    = FT_MulFix( zone->org_top,    scale ) + delta;
      zone->cur_bottom = FT_MulFix( zone->org_bottom, scale ) + delta;
      zone->cur_ref    = FT_MulFix( zone->org_ref,    scale ) + delta;
      zone->cur_delta  = FT_MulFix( zone->org_delta,  scale );

      /* round scaled reference position */
      zone->cur_ref = FT_PIX_ROUND( zone->cur_ref );

    }
  }

  /* process the families now */

  for ( num = 0; num < 2; num++ )
  {
    PSH_Blue_Zone   zone1, zone2;
    FT_UInt         count1, count2;
    PSH_Blue_Table  normal, family;

    switch ( num )
    {
    case 0:
      normal = &blues->normal_top;
      family = &blues->family_top;
      break;

    default:
      normal = &blues->normal_bottom;
      family = &blues->family_bottom;
    }

    zone1  = normal->zones;
    count1 = normal->count;

    for ( ; count1 > 0; count1--, zone1++ )
    {
      /* try to find a family zone whose reference position is less */
      /* than 1 pixel far from the current zone                     */
      zone2  = family->zones;
      count2 = family->count;

      for ( ; count2 > 0; count2--, zone2++ )
      {
        FT_Pos  Delta;

        Delta = zone1->org_ref - zone2->org_ref;
        if ( Delta < 0 )
          Delta = -Delta;

        if ( FT_MulFix( Delta, scale ) < 64 )
        {
          zone1->cur_top    = zone2->cur_top;
          zone1->cur_bottom = zone2->cur_bottom;
          zone1->cur_ref    = zone2->cur_ref;
          zone1->cur_delta  = zone2->cur_delta;
          break;
        }
      }
    }
  }
}
