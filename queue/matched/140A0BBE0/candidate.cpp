// tt_interpolate_deltas from the published source of FreeType 2.9.1 (src/truetype/ttgxvar.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2004-2018 by David Turner, Robert Wilhelm, Werner Lemberg, and George Williams.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

typedef signed long FT_Pos;
typedef struct FT_Vector_
{
  FT_Pos x; /* 0x000 */
  FT_Pos y; /* 0x004 */
} FT_Vector;
typedef struct FT_Outline_
{
  short n_contours;              /* 0x000 */
  unsigned char  unk0x002[0x16]; /* 0x002 */
  short* contours;               /* 0x018 */
  unsigned char  unk0x020[0x8];  /* 0x020 */
} FT_Outline;
typedef unsigned char FT_Bool;
typedef signed short FT_Short;
typedef signed int FT_Int;

// tt_delta_interpolate
void sub_0000000140A0BA00(int p1, int p2, int ref1, int ref2, FT_Vector* in_points, FT_Vector* out_points);   // 0x0000000140A0BA00

static void tt_delta_shift(int p1, int p2, int ref, FT_Vector* in_points, FT_Vector* out_points)
{
  int        p;
  FT_Vector  delta;

  delta.x = out_points[ref].x - in_points[ref].x;
  delta.y = out_points[ref].y - in_points[ref].y;

  if ( delta.x == 0 && delta.y == 0 )
    return;

  for ( p = p1; p < ref; p++ )
  {
    out_points[p].x += delta.x;
    out_points[p].y += delta.y;
  }

  for ( p = ref + 1; p <= p2; p++ )
  {
    out_points[p].x += delta.x;
    out_points[p].y += delta.y;
  }
}

// 0x0000000140A0BBE0
void sub_0000000140A0BBE0(FT_Outline* outline, FT_Vector* out_points, FT_Vector* in_points, FT_Bool* has_delta)
{
  FT_Int  first_point;
  FT_Int  end_point;

  FT_Int  first_delta;
  FT_Int  cur_delta;

  FT_Int    point;
  FT_Short  contour;

  /* ignore empty outlines */
  if ( !outline->n_contours )
    return;

  contour = 0;
  point   = 0;

  do
  {
    end_point   = outline->contours[contour];
    first_point = point;

    /* search first point that has a delta */
    while ( point <= end_point && !has_delta[point] )
      point++;

    if ( point <= end_point )
    {
      first_delta = point;
      cur_delta   = point;

      point++;

      while ( point <= end_point )
      {
        /* search next point that has a delta  */
        /* and interpolate intermediate points */
        if ( has_delta[point] )
        {
          sub_0000000140A0BA00( cur_delta + 1,
                                point - 1,
                                cur_delta,
                                point,
                                in_points,
                                out_points );
          cur_delta = point;
        }

        point++;
      }

      /* shift contour if we only have a single delta */
      if ( cur_delta == first_delta )
        tt_delta_shift( first_point,
                        end_point,
                        cur_delta,
                        in_points,
                        out_points );
      else
      {
        /* otherwise handle remaining points       */
        /* at the end and beginning of the contour */
        sub_0000000140A0BA00( cur_delta + 1,
                              end_point,
                              cur_delta,
                              first_delta,
                              in_points,
                              out_points );

        if ( first_delta > 0 )
          sub_0000000140A0BA00( first_point,
                                first_delta - 1,
                                cur_delta,
                                first_delta,
                                in_points,
                                out_points );
      }
    }
    contour++;

  } while ( contour < outline->n_contours );
}
