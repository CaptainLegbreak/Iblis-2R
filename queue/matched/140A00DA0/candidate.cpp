// psh_glyph_interpolate_other_points from the published source of FreeType 2.9.1 (src/pshinter/pshalgo.c, src/base/ftcalc.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2001-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define NULL  0
#define PSH_POINT_FITTED      32U
#define psh_point_is_fitted( p )    ( (p)->flags2 & PSH_POINT_FITTED )

typedef __int64 FT_Int64;
typedef unsigned __int64 FT_UInt64;
typedef signed long FT_Pos;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_Fixed;
typedef struct PSH_GlobalsRec_* PSH_Globals;
typedef struct PSH_DimensionRec_
{
  unsigned char  unk0x000[0xC4]; /* 0x000 */
  FT_Fixed scale_mult;           /* 0x0C4 */
  FT_Fixed scale_delta;          /* 0x0C8 */
} PSH_DimensionRec, *PSH_Dimension;
typedef struct PSH_GlobalsRec_
{
  unsigned char  unk0x000[0x8];   /* 0x000 */
  PSH_DimensionRec dimension[2];  /* 0x008 */
  unsigned char  unk0x1A0[0x828]; /* 0x1A0 */
} PSH_GlobalsRec;
typedef struct PSH_PointRec_* PSH_Point;
typedef struct PSH_ContourRec_* PSH_Contour;
typedef struct PSH_PointRec_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  PSH_Point next;                /* 0x008 */
  unsigned char  unk0x010[0xC];  /* 0x010 */
  FT_UInt flags2;                /* 0x01C */
  unsigned char  unk0x020[0x10]; /* 0x020 */
  FT_Pos org_u;                  /* 0x030 */
  unsigned char  unk0x034[0x4];  /* 0x034 */
  FT_Pos cur_u;                  /* 0x038 */
  unsigned char  unk0x03C[0x4];  /* 0x03C */
} PSH_PointRec;
typedef struct PSH_ContourRec_
{
  PSH_Point start;              /* 0x000 */
  FT_UInt count;                /* 0x008 */
  unsigned char  unk0x00C[0x4]; /* 0x00C */
} PSH_ContourRec;
typedef struct PSH_GlyphRec_
{
  unsigned char  unk0x000[0x4];  /* 0x000 */
  FT_UInt num_contours;          /* 0x004 */
  unsigned char  unk0x008[0x8];  /* 0x008 */
  PSH_Contour contours;          /* 0x010 */
  unsigned char  unk0x018[0x10]; /* 0x018 */
  PSH_Globals globals;           /* 0x028 */
  unsigned char  unk0x030[0xA8]; /* 0x030 */
} PSH_GlyphRec, *PSH_Glyph;

static __forceinline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{
    FT_Int64 ab = (FT_Int64)a_ * (FT_Int64)b_;
    return (FT_Long)( ( ab + 0x8000L - ( ab < 0 ) ) >> 16 );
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

// 0x0000000140A00DA0
void sub_0000000140A00DA0(PSH_Glyph glyph, FT_Int dimension)
{
  PSH_Dimension  dim          = &glyph->globals->dimension[dimension];
  FT_Fixed       scale        = dim->scale_mult;
  FT_Fixed       delta        = dim->scale_delta;
  PSH_Contour    contour      = glyph->contours;
  FT_UInt        num_contours = glyph->num_contours;

  for ( ; num_contours > 0; num_contours--, contour++ )
  {
    PSH_Point  start = contour->start;
    PSH_Point  first, next, point;
    FT_UInt    fit_count;

    /* count the number of strong points in this contour */
    next      = start + contour->count;
    fit_count = 0;
    first     = NULL;

    for ( point = start; point < next; point++ )
      if ( psh_point_is_fitted( point ) )
      {
        if ( !first )
          first = point;

        fit_count++;
      }

    /* if there are less than 2 fitted points in the contour, we */
    /* simply scale and eventually translate the contour points  */
    if ( fit_count < 2 )
    {
      if ( fit_count == 1 )
        delta = first->cur_u - FT_MulFix( first->org_u, scale );

      for ( point = start; point < next; point++ )
        if ( point != first )
          point->cur_u = FT_MulFix( point->org_u, scale ) + delta;

      goto Next_Contour;
    }

    /* there are more than 2 strong points in this contour; we */
    /* need to interpolate weak points between them            */
    start = first;
    do
    {
      /* skip consecutive fitted points */
      for (;;)
      {
        next = first->next;
        if ( next == start )
          goto Next_Contour;

        if ( !psh_point_is_fitted( next ) )
          break;

        first = next;
      }

      /* find next fitted point after unfitted one */
      for (;;)
      {
        next = next->next;
        if ( psh_point_is_fitted( next ) )
          break;
      }

      /* now interpolate between them */
      {
        FT_Pos    org_a, org_ab, cur_a, cur_ab;
        FT_Pos    org_c, org_ac, cur_c;
        FT_Fixed  scale_ab;

        if ( first->org_u <= next->org_u )
        {
          org_a  = first->org_u;
          cur_a  = first->cur_u;
          org_ab = next->org_u - org_a;
          cur_ab = next->cur_u - cur_a;
        }
        else
        {
          org_a  = next->org_u;
          cur_a  = next->cur_u;
          org_ab = first->org_u - org_a;
          cur_ab = first->cur_u - cur_a;
        }

        scale_ab = 0x10000L;
        if ( org_ab > 0 )
          scale_ab = FT_DivFix( cur_ab, org_ab );

        point = first->next;
        do
        {
          org_c  = point->org_u;
          org_ac = org_c - org_a;

          if ( org_ac <= 0 )
          {
            /* on the left of the interpolation zone */
            cur_c = cur_a + FT_MulFix( org_ac, scale );
          }
          else if ( org_ac >= org_ab )
          {
            /* on the right on the interpolation zone */
            cur_c = cur_a + cur_ab + FT_MulFix( org_ac - org_ab, scale );
          }
          else
          {
            /* within the interpolation zone */
            cur_c = cur_a + FT_MulFix( org_ac, scale_ab );
          }

          point->cur_u = cur_c;

          point = point->next;

        } while ( point != next );
      }

      /* keep going until all points in the contours have been processed */
      first = next;

    } while ( first != start );

  Next_Contour:
    ;
  }
}
