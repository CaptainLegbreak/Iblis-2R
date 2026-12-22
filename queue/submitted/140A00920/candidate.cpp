// psh_glyph_find_strong_points from the published source of FreeType 2.9.1 (src/pshinter/pshalgo.c, src/base/ftcalc.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2001-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define PSH_DIR_VERTICAL    1
#define PSH_DIR_HORIZONTAL  2
#define PSH_STRONG_THRESHOLD  32
#define PSH_STRONG_THRESHOLD_MAXIMUM  30
#define FT_MIN( a, b )  ( (a) < (b) ? (a) : (b) )
#define PSH_POINT_STRONG      16U
#define psh_point_is_strong( p )    ( (p)->flags2 & PSH_POINT_STRONG )
#define psh_point_set_strong( p )    (p)->flags2 |= PSH_POINT_STRONG

typedef unsigned __int64 FT_UInt64;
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
  unsigned char  unk0x0C8[0x4];  /* 0x0C8 */
} PSH_DimensionRec, *PSH_Dimension;
typedef struct PSH_GlobalsRec_
{
  unsigned char  unk0x000[0x8];   /* 0x000 */
  PSH_DimensionRec dimension[2];  /* 0x008 */
  unsigned char  unk0x1A0[0x828]; /* 0x1A0 */
} PSH_GlobalsRec;
typedef struct PS_MaskRec_
{
  unsigned char  unk0x000[0x10]; /* 0x000 */
  FT_UInt end_point;             /* 0x010 */
  unsigned char  unk0x014[0x4];  /* 0x014 */
} PS_MaskRec, *PS_Mask;
typedef struct PS_Mask_TableRec_
{
  FT_UInt num_masks;            /* 0x000 */
  unsigned char  unk0x004[0x4]; /* 0x004 */
  PS_Mask masks;                /* 0x008 */
} PS_Mask_TableRec, *PS_Mask_Table;
typedef struct PSH_HintRec_* PSH_Hint;
typedef struct PSH_HintRec_  PSH_HintRec;
typedef struct PSH_Hint_TableRec_
{
  unsigned char  unk0x000[0x38]; /* 0x000 */
  PS_Mask_Table hint_masks;      /* 0x038 */
  unsigned char  unk0x040[0x8];  /* 0x040 */
} PSH_Hint_TableRec, *PSH_Hint_Table;
typedef struct PSH_PointRec_* PSH_Point;
typedef struct PSH_PointRec_
{
  unsigned char  unk0x000[0x1C]; /* 0x000 */
  FT_UInt flags2;                /* 0x01C */
  unsigned char  unk0x020[0x8];  /* 0x020 */
  PSH_Hint hint;                 /* 0x028 */
  unsigned char  unk0x030[0x10]; /* 0x030 */
} PSH_PointRec;
typedef struct PSH_GlyphRec_
{
  FT_UInt num_points;               /* 0x000 */
  unsigned char  unk0x004[0x4];     /* 0x004 */
  PSH_Point points;                 /* 0x008 */
  unsigned char  unk0x010[0x18];    /* 0x010 */
  PSH_Globals globals;              /* 0x028 */
  PSH_Hint_TableRec hint_tables[2]; /* 0x030 */
  unsigned char  unk0x0C0[0x18];    /* 0x0C0 */
} PSH_GlyphRec, *PSH_Glyph;

// psh_hint_table_activate_mask
void sub_00000001409FFB70(PSH_Hint_Table table, PS_Mask hint_mask);   // 0x00000001409FFB70
// psh_hint_table_find_strong_points
void sub_0000000140A00700(PSH_Hint_Table table, PSH_Point point, FT_UInt count, FT_Int threshold, FT_Int major_dir);   // 0x0000000140A00700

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

// 0x0000000140A00920
void sub_0000000140A00920(PSH_Glyph glyph, FT_Int dimension)
{
  /* a point is `strong' if it is located on a stem edge and       */
  /* has an `in' or `out' tangent parallel to the hint's direction */

  PSH_Hint_Table  table     = &glyph->hint_tables[dimension];
  PS_Mask         mask      = table->hint_masks->masks;
  FT_UInt         num_masks = table->hint_masks->num_masks;
  FT_UInt         first     = 0;
  FT_Int          major_dir = ( dimension == 0 ) ? PSH_DIR_VERTICAL
                                                 : PSH_DIR_HORIZONTAL;
  PSH_Dimension   dim       = &glyph->globals->dimension[dimension];
  FT_Fixed        scale     = dim->scale_mult;
  FT_Int          threshold;

  threshold = (FT_Int)FT_DivFix( PSH_STRONG_THRESHOLD, scale );
  if ( threshold > PSH_STRONG_THRESHOLD_MAXIMUM )
    threshold = PSH_STRONG_THRESHOLD_MAXIMUM;

  /* process secondary hints to `selected' points */
  if ( num_masks > 1 && glyph->num_points > 0 )
  {
    /* the `endchar' op can reduce the number of points */
    first = mask->end_point > glyph->num_points
              ? glyph->num_points
              : mask->end_point;
    mask++;
    for ( ; num_masks > 1; num_masks--, mask++ )
    {
      FT_UInt  next = FT_MIN( mask->end_point, glyph->num_points );

      if ( next > first )
      {
        FT_UInt    count = next - first;
        PSH_Point  point = glyph->points + first;

        sub_00000001409FFB70( table, mask );

        sub_0000000140A00700( table, point, count,
                                           threshold, major_dir );
      }
      first = next;
    }
  }

  /* process primary hints for all points */
  if ( num_masks == 1 )
  {
    FT_UInt    count = glyph->num_points;
    PSH_Point  point = glyph->points;

    sub_00000001409FFB70( table, table->hint_masks->masks );

    sub_0000000140A00700( table, point, count,
                                       threshold, major_dir );
  }

  /* now, certain points may have been attached to a hint and */
  /* not marked as strong; update their flags then            */
  {
    FT_UInt    count = glyph->num_points;
    PSH_Point  point = glyph->points;

    for ( ; count > 0; count--, point++ )
      if ( point->hint && !psh_point_is_strong( point ) )
        psh_point_set_strong( point );
  }
}
