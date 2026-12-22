// psh_hint_table_find_strong_points from the published source of FreeType 2.9.1 (src/pshinter/pshalgo.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2001-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define PSH_POINT_STRONG      16U
#define psh_point_is_strong( p )    ( (p)->flags2 & PSH_POINT_STRONG )
#define PSH_DIR_COMPARE( d1, d2 )   ( (d1) == (d2) || (d1) == -(d2) )
#define psh_point_set_strong( p )    (p)->flags2 |= PSH_POINT_STRONG
#define PSH_POINT_EDGE_MIN   512U
#define PSH_POINT_EDGE_MAX  1024U
#define PSH_POINT_EXTREMUM    64U
#define psh_point_is_extremum( p )  ( (p)->flags2 & PSH_POINT_EXTREMUM )
#define PSH_DIR_HORIZONTAL  2
#define PSH_POINT_POSITIVE   128U
#define PSH_POINT_NEGATIVE   256U

typedef signed long FT_Pos;
typedef signed char FT_Char;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef struct PSH_HintRec_* PSH_Hint;
typedef struct PSH_HintRec_
{
  FT_Int org_pos;                /* 0x000 */
  FT_Int org_len;                /* 0x004 */
  unsigned char  unk0x008[0x20]; /* 0x008 */
} PSH_HintRec;
typedef struct PSH_Hint_TableRec_
{
  unsigned char  unk0x000[0x4];  /* 0x000 */
  FT_UInt num_hints;             /* 0x004 */
  unsigned char  unk0x008[0x8];  /* 0x008 */
  PSH_Hint* sort;                /* 0x010 */
  unsigned char  unk0x018[0x30]; /* 0x018 */
} PSH_Hint_TableRec, *PSH_Hint_Table;
typedef struct PSH_PointRec_* PSH_Point;
typedef struct PSH_PointRec_
{
  unsigned char  unk0x000[0x1C]; /* 0x000 */
  FT_UInt flags2;                /* 0x01C */
  FT_Char dir_in;                /* 0x020 */
  FT_Char dir_out;               /* 0x021 */
  unsigned char  unk0x022[0x6];  /* 0x022 */
  PSH_Hint hint;                 /* 0x028 */
  FT_Pos org_u;                  /* 0x030 */
  unsigned char  unk0x034[0xC];  /* 0x034 */
} PSH_PointRec;

// 0x0000000140A00700
void sub_0000000140A00700(PSH_Hint_Table table, PSH_Point point, FT_UInt count, FT_Int threshold, FT_Int major_dir)
{
  PSH_Hint*  sort      = table->sort;
  FT_UInt    num_hints = table->num_hints;

  for ( ; count > 0; count--, point++ )
  {
    FT_Int  point_dir = 0;
    FT_Pos  org_u     = point->org_u;

    if ( psh_point_is_strong( point ) )
      continue;

    if ( PSH_DIR_COMPARE( point->dir_in, major_dir ) )
      point_dir = point->dir_in;

    else if ( PSH_DIR_COMPARE( point->dir_out, major_dir ) )
      point_dir = point->dir_out;

    if ( point_dir )
    {
      if ( point_dir == major_dir )
      {
        FT_UInt  nn;

        for ( nn = 0; nn < num_hints; nn++ )
        {
          PSH_Hint  hint = sort[nn];
          FT_Pos    d    = org_u - hint->org_pos;

          if ( d < threshold && -d < threshold )
          {
            psh_point_set_strong( point );
            point->flags2 |= PSH_POINT_EDGE_MIN;
            point->hint    = hint;
            break;
          }
        }
      }
      else if ( point_dir == -major_dir )
      {
        FT_UInt  nn;

        for ( nn = 0; nn < num_hints; nn++ )
        {
          PSH_Hint  hint = sort[nn];
          FT_Pos    d    = org_u - hint->org_pos - hint->org_len;

          if ( d < threshold && -d < threshold )
          {
            psh_point_set_strong( point );
            point->flags2 |= PSH_POINT_EDGE_MAX;
            point->hint    = hint;
            break;
          }
        }
      }
    }

    else if ( psh_point_is_extremum( point ) )
    {
      /* treat extrema as special cases for stem edge alignment */
      FT_UInt  nn, min_flag, max_flag;

      if ( major_dir == PSH_DIR_HORIZONTAL )
      {
        min_flag = PSH_POINT_POSITIVE;
        max_flag = PSH_POINT_NEGATIVE;
      }
      else
      {
        min_flag = PSH_POINT_NEGATIVE;
        max_flag = PSH_POINT_POSITIVE;
      }

      if ( point->flags2 & min_flag )
      {
        for ( nn = 0; nn < num_hints; nn++ )
        {
          PSH_Hint  hint = sort[nn];
          FT_Pos    d    = org_u - hint->org_pos;

          if ( d < threshold && -d < threshold )
          {
            point->flags2 |= PSH_POINT_EDGE_MIN;
            point->hint    = hint;
            psh_point_set_strong( point );
            break;
          }
        }
      }
      else if ( point->flags2 & max_flag )
      {
        for ( nn = 0; nn < num_hints; nn++ )
        {
          PSH_Hint  hint = sort[nn];
          FT_Pos    d    = org_u - hint->org_pos - hint->org_len;

          if ( d < threshold && -d < threshold )
          {
            point->flags2 |= PSH_POINT_EDGE_MAX;
            point->hint    = hint;
            psh_point_set_strong( point );
            break;
          }
        }
      }

      if ( !point->hint )
      {
        for ( nn = 0; nn < num_hints; nn++ )
        {
          PSH_Hint  hint = sort[nn];

          if ( org_u >= hint->org_pos                 &&
              org_u <= hint->org_pos + hint->org_len )
          {
            point->hint = hint;
            break;
          }
        }
      }
    }

  }
}
