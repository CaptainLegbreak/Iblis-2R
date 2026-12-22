// psh_glyph_compute_inflections from the published source of FreeType 2.9.1 (src/pshinter/pshalgo.c, src/base/ftcalc.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2001-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define psh_corner_orientation  ft_corner_orientation
#define PSH_POINT_INFLEX  4U
#define psh_point_set_inflex( p )  (p)->flags |= PSH_POINT_INFLEX

typedef __int64 FT_Int64;
typedef signed long FT_Pos;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef struct PSH_PointRec_* PSH_Point;
typedef struct PSH_ContourRec_* PSH_Contour;
typedef struct PSH_PointRec_
{
  PSH_Point prev;                /* 0x000 */
  PSH_Point next;                /* 0x008 */
  unsigned char  unk0x010[0x8];  /* 0x010 */
  FT_UInt flags;                 /* 0x018 */
  unsigned char  unk0x01C[0x14]; /* 0x01C */
  FT_Pos org_u;                  /* 0x030 */
  FT_Pos org_v;                  /* 0x034 */
  unsigned char  unk0x038[0x8];  /* 0x038 */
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
  unsigned char  unk0x018[0xC0]; /* 0x018 */
} PSH_GlyphRec, *PSH_Glyph;

static __forceinline FT_Int ft_corner_orientation(FT_Pos in_x, FT_Pos in_y, FT_Pos out_x, FT_Pos out_y)
{
    FT_Int64 delta = (FT_Int64)in_x * out_y - (FT_Int64)in_y * out_x;
    return ( delta > 0 ) - ( delta < 0 );
  }

// 0x0000000140A000D0
void sub_0000000140A000D0(PSH_Glyph glyph)
{
  FT_UInt  n;

  for ( n = 0; n < glyph->num_contours; n++ )
  {
    PSH_Point  first, start, end, before, after;
    FT_Pos     in_x, in_y, out_x, out_y;
    FT_Int     orient_prev, orient_cur;
    FT_Int     finished = 0;

    /* we need at least 4 points to create an inflection point */
    if ( glyph->contours[n].count < 4 )
      continue;

    /* compute first segment in contour */
    first = glyph->contours[n].start;

    start = end = first;
    do
    {
      end = end->next;
      if ( end == first )
        goto Skip;

      in_x = end->org_u - start->org_u;
      in_y = end->org_v - start->org_v;

    } while ( in_x == 0 && in_y == 0 );

    /* extend the segment start whenever possible */
    before = start;
    do
    {
      do
      {
        start  = before;
        before = before->prev;
        if ( before == first )
          goto Skip;

        out_x = start->org_u - before->org_u;
        out_y = start->org_v - before->org_v;

      } while ( out_x == 0 && out_y == 0 );

      orient_prev = psh_corner_orientation( in_x, in_y, out_x, out_y );

    } while ( orient_prev == 0 );

    first = start;
    in_x  = out_x;
    in_y  = out_y;

    /* now, process all segments in the contour */
    do
    {
      /* first, extend current segment's end whenever possible */
      after = end;
      do
      {
        do
        {
          end   = after;
          after = after->next;
          if ( after == first )
            finished = 1;

          out_x = after->org_u - end->org_u;
          out_y = after->org_v - end->org_v;

        } while ( out_x == 0 && out_y == 0 );

        orient_cur = psh_corner_orientation( in_x, in_y, out_x, out_y );

      } while ( orient_cur == 0 );

      if ( ( orient_cur ^ orient_prev ) < 0 )
      {
        do
        {
          psh_point_set_inflex( start );
          start = start->next;
        }
        while ( start != end );

        psh_point_set_inflex( start );
      }

      start       = end;
      end         = after;
      orient_prev = orient_cur;
      in_x        = out_x;
      in_y        = out_y;

    } while ( !finished );

  Skip:
    ;
  }
}
