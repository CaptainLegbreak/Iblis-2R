// psh_hint_align from the published source of FreeType 2.9.1 (src/pshinter/pshalgo.c, src/base/ftcalc.c, src/pshinter/pshglob.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2001-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define PSH_HINT_FITTED  8U
#define psh_hint_is_fitted( x )  ( ( (x)->flags & PSH_HINT_FITTED ) != 0 )
#define psh_hint_set_fitted( x )  (x)->flags |=  PSH_HINT_FITTED
#define PSH_BLUE_ALIGN_NONE  0
#define PSH_BLUE_ALIGN_TOP   1
#define PSH_BLUE_ALIGN_BOT   2
#define FT_TYPEOF( type )
#define FT_PIX_FLOOR( x )     ( (x) & ~FT_TYPEOF( x )63 )
#define FT_PIX_ROUND( x )     FT_PIX_FLOOR( (x) + 32 )
#define FT_ABS( a )     ( (a) < 0 ? -(a) : (a) )

typedef __int64 FT_Int64;
typedef signed long FT_Pos;
typedef unsigned char FT_Bool;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef signed long FT_Fixed;
typedef struct PSH_GlobalsRec_* PSH_Globals;
typedef struct PSH_WidthRec_
{
  unsigned char  unk0x000[0x4]; /* 0x000 */
  FT_Pos cur;                   /* 0x004 */
  unsigned char  unk0x008[0x4]; /* 0x008 */
} PSH_WidthRec, *PSH_Width;
typedef struct PSH_WidthsRec_
{
  FT_UInt count;           /* 0x000 */
  PSH_WidthRec widths[16]; /* 0x004 */
} PSH_WidthsRec, *PSH_Widths;
typedef struct PSH_DimensionRec_
{
  PSH_WidthsRec stdw;   /* 0x000 */
  FT_Fixed scale_mult;  /* 0x0C4 */
  FT_Fixed scale_delta; /* 0x0C8 */
} PSH_DimensionRec, *PSH_Dimension;
typedef struct PSH_Blue_ZoneRec_
{
  unsigned char  unk0x000[0x8]; /* 0x000 */
  FT_Int org_top;               /* 0x008 */
  FT_Int org_bottom;            /* 0x00C */
  FT_Pos cur_ref;               /* 0x010 */
  unsigned char  unk0x014[0xC]; /* 0x014 */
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
  unsigned char  unk0x408[0x410];  /* 0x408 */
  FT_Int blue_threshold;           /* 0x818 */
  FT_Int blue_fuzz;                /* 0x81C */
  FT_Bool no_overshoots;           /* 0x820 */
  unsigned char  unk0x821[0x3];    /* 0x821 */
} PSH_BluesRec, *PSH_Blues;
typedef struct PSH_GlobalsRec_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  PSH_DimensionRec dimension[2]; /* 0x008 */
  PSH_BluesRec blues;            /* 0x1A0 */
  unsigned char  unk0x9C4[0x4];  /* 0x9C4 */
} PSH_GlobalsRec;
typedef struct PSH_AlignmentRec_
{
  int align;        /* 0x000 */
  FT_Pos align_top; /* 0x004 */
  FT_Pos align_bot; /* 0x008 */
} PSH_AlignmentRec, *PSH_Alignment;
typedef struct PSH_HintRec_* PSH_Hint;
typedef struct PSH_HintRec_
{
  FT_Int org_pos;               /* 0x000 */
  FT_Int org_len;               /* 0x004 */
  FT_Pos cur_pos;               /* 0x008 */
  FT_Pos cur_len;               /* 0x00C */
  FT_UInt flags;                /* 0x010 */
  unsigned char  unk0x014[0x4]; /* 0x014 */
  PSH_Hint parent;              /* 0x018 */
  unsigned char  unk0x020[0x8]; /* 0x020 */
} PSH_HintRec;
typedef struct PSH_GlyphRec_
{
  unsigned char  unk0x000[0xCC]; /* 0x000 */
  FT_Bool do_horz_hints;         /* 0x0CC */
  FT_Bool do_vert_hints;         /* 0x0CD */
  FT_Bool do_horz_snapping;      /* 0x0CE */
  FT_Bool do_vert_snapping;      /* 0x0CF */
  FT_Bool do_stem_adjust;        /* 0x0D0 */
  unsigned char  unk0x0D1[0x7];  /* 0x0D1 */
} PSH_GlyphRec, *PSH_Glyph;

static __forceinline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{
    FT_Int64 ab = (FT_Int64)a_ * (FT_Int64)b_;
    return (FT_Long)( ( ab + 0x8000L - ( ab < 0 ) ) >> 16 );
  }

static void psh_blues_snap_stem(PSH_Blues blues, FT_Int stem_top, FT_Int stem_bot, PSH_Alignment alignment)
{
  PSH_Blue_Table  table;
  FT_UInt         count;
  FT_Pos          delta;
  PSH_Blue_Zone   zone;
  FT_Int          no_shoots;

  alignment->align = PSH_BLUE_ALIGN_NONE;

  no_shoots = blues->no_overshoots;

  /* look up stem top in top zones table */
  table = &blues->normal_top;
  count = table->count;
  zone  = table->zones;

  for ( ; count > 0; count--, zone++ )
  {
    delta = stem_top - zone->org_bottom;
    if ( delta < -blues->blue_fuzz )
      break;

    if ( stem_top <= zone->org_top + blues->blue_fuzz )
    {
      if ( no_shoots || delta <= blues->blue_threshold )
      {
        alignment->align    |= PSH_BLUE_ALIGN_TOP;
        alignment->align_top = zone->cur_ref;
      }
      break;
    }
  }

  /* look up stem bottom in bottom zones table */
  table = &blues->normal_bottom;
  count = table->count;
  zone  = table->zones + count-1;

  for ( ; count > 0; count--, zone-- )
  {
    delta = zone->org_top - stem_bot;
    if ( delta < -blues->blue_fuzz )
      break;

    if ( stem_bot >= zone->org_bottom - blues->blue_fuzz )
    {
      if ( no_shoots || delta < blues->blue_threshold )
      {
        alignment->align    |= PSH_BLUE_ALIGN_BOT;
        alignment->align_bot = zone->cur_ref;
      }
      break;
    }
  }
}

static FT_Pos psh_dimension_quantize_len(PSH_Dimension dim, FT_Pos len, FT_Bool do_snapping)
{
  if ( len <= 64 )
    len = 64;
  else
  {
    FT_Pos  delta = len - dim->stdw.widths[0].cur;

    if ( delta < 0 )
      delta = -delta;

    if ( delta < 40 )
    {
      len = dim->stdw.widths[0].cur;
      if ( len < 48 )
        len = 48;
    }

    if ( len < 3 * 64 )
    {
      delta = ( len & 63 );
      len  &= -64;

      if ( delta < 10 )
        len += delta;

      else if ( delta < 32 )
        len += 10;

      else if ( delta < 54 )
        len += 54;

      else
        len += delta;
    }
    else
      len = FT_PIX_ROUND( len );
  }

  if ( do_snapping )
    len = FT_PIX_ROUND( len );

  return  len;
}

static FT_Fixed psh_hint_snap_stem_side_delta(FT_Fixed pos, FT_Fixed len)
{
  FT_Fixed  delta1 = FT_PIX_ROUND( pos ) - pos;
  FT_Fixed  delta2 = FT_PIX_ROUND( pos + len ) - pos - len;

  if ( FT_ABS( delta1 ) <= FT_ABS( delta2 ) )
    return delta1;
  else
    return delta2;
}

// 0x00000001409FFC70
void sub_00000001409FFC70(PSH_Hint hint, PSH_Globals globals, FT_Int dimension, PSH_Glyph glyph)
{
  PSH_Dimension  dim   = &globals->dimension[dimension];
  FT_Fixed       scale = dim->scale_mult;
  FT_Fixed       delta = dim->scale_delta;

  if ( !psh_hint_is_fitted( hint ) )
  {
    FT_Pos  pos = FT_MulFix( hint->org_pos, scale ) + delta;
    FT_Pos  len = FT_MulFix( hint->org_len, scale );

    FT_Int            do_snapping;
    FT_Pos            fit_len;
    PSH_AlignmentRec  align;

    /* ignore stem alignments when requested through the hint flags */
    if ( ( dimension == 0 && !glyph->do_horz_hints ) ||
         ( dimension == 1 && !glyph->do_vert_hints ) )
    {
      hint->cur_pos = pos;
      hint->cur_len = len;

      psh_hint_set_fitted( hint );
      return;
    }

    /* perform stem snapping when requested - this is necessary
     * for monochrome and LCD hinting modes only
     */
    do_snapping = ( dimension == 0 && glyph->do_horz_snapping ) ||
                  ( dimension == 1 && glyph->do_vert_snapping );

    hint->cur_len = fit_len = len;

    /* check blue zones for horizontal stems */
    align.align     = PSH_BLUE_ALIGN_NONE;
    align.align_bot = align.align_top = 0;

    if ( dimension == 1 )
      psh_blues_snap_stem( &globals->blues,
                           hint->org_pos + hint->org_len,
                           hint->org_pos,
                           &align );

    switch ( align.align )
    {
    case PSH_BLUE_ALIGN_TOP:
      /* the top of the stem is aligned against a blue zone */
      hint->cur_pos = align.align_top - fit_len;
      break;

    case PSH_BLUE_ALIGN_BOT:
      /* the bottom of the stem is aligned against a blue zone */
      hint->cur_pos = align.align_bot;
      break;

    case PSH_BLUE_ALIGN_TOP | PSH_BLUE_ALIGN_BOT:
      /* both edges of the stem are aligned against blue zones */
      hint->cur_pos = align.align_bot;
      hint->cur_len = align.align_top - align.align_bot;
      break;

    default:
      {
        PSH_Hint  parent = hint->parent;

        if ( parent )
        {
          FT_Pos  par_org_center, par_cur_center;
          FT_Pos  cur_org_center, cur_delta;

          /* ensure that parent is already fitted */
          if ( !psh_hint_is_fitted( parent ) )
            sub_00000001409FFC70( parent, globals, dimension, glyph );

          /* keep original relation between hints, this is, use the */
          /* scaled distance between the centers of the hints to    */
          /* compute the new position                               */
          par_org_center = parent->org_pos + ( parent->org_len >> 1 );
          par_cur_center = parent->cur_pos + ( parent->cur_len >> 1 );
          cur_org_center = hint->org_pos   + ( hint->org_len   >> 1 );

          cur_delta = FT_MulFix( cur_org_center - par_org_center, scale );
          pos       = par_cur_center + cur_delta - ( len >> 1 );
        }

        hint->cur_pos = pos;
        hint->cur_len = fit_len;

        /* Stem adjustment tries to snap stem widths to standard
         * ones.  This is important to prevent unpleasant rounding
         * artefacts.
         */
        if ( glyph->do_stem_adjust )
        {
          if ( len <= 64 )
          {
            /* the stem is less than one pixel; we will center it
             * around the nearest pixel center
             */
            if ( len >= 32 )
            {
              /* This is a special case where we also widen the stem
               * and align it to the pixel grid.
               *
               *   stem_center          = pos + (len/2)
               *   nearest_pixel_center = FT_ROUND(stem_center-32)+32
               *   new_pos              = nearest_pixel_center-32
               *                        = FT_ROUND(stem_center-32)
               *                        = FT_FLOOR(stem_center-32+32)
               *                        = FT_FLOOR(stem_center)
               *   new_len              = 64
               */
              pos = FT_PIX_FLOOR( pos + ( len >> 1 ) );
              len = 64;
            }
            else if ( len > 0 )
            {
              /* This is a very small stem; we simply align it to the
               * pixel grid, trying to find the minimum displacement.
               *
               * left               = pos
               * right              = pos + len
               * left_nearest_edge  = ROUND(pos)
               * right_nearest_edge = ROUND(right)
               *
               * if ( ABS(left_nearest_edge - left) <=
               *      ABS(right_nearest_edge - right) )
               *    new_pos = left
               * else
               *    new_pos = right
               */
              FT_Pos  left_nearest  = FT_PIX_ROUND( pos );
              FT_Pos  right_nearest = FT_PIX_ROUND( pos + len );
              FT_Pos  left_disp     = left_nearest - pos;
              FT_Pos  right_disp    = right_nearest - ( pos + len );

              if ( left_disp < 0 )
                left_disp = -left_disp;
              if ( right_disp < 0 )
                right_disp = -right_disp;
              if ( left_disp <= right_disp )
                pos = left_nearest;
              else
                pos = right_nearest;
            }
            else
            {
              /* this is a ghost stem; we simply round it */
              pos = FT_PIX_ROUND( pos );
            }
          }
          else
          {
            len = psh_dimension_quantize_len( dim, len, 0 );
          }
        }

        /* now that we have a good hinted stem width, try to position */
        /* the stem along a pixel grid integer coordinate             */
        hint->cur_pos = pos + psh_hint_snap_stem_side_delta( pos, len );
        hint->cur_len = len;
      }
    }

    if ( do_snapping )
    {
      pos = hint->cur_pos;
      len = hint->cur_len;

      if ( len < 64 )
        len = 64;
      else
        len = FT_PIX_ROUND( len );

      switch ( align.align )
      {
        case PSH_BLUE_ALIGN_TOP:
          hint->cur_pos = align.align_top - len;
          hint->cur_len = len;
          break;

        case PSH_BLUE_ALIGN_BOT:
          hint->cur_len = len;
          break;

        case PSH_BLUE_ALIGN_BOT | PSH_BLUE_ALIGN_TOP:
          /* don't touch */
          break;

        default:
          hint->cur_len = len;
          if ( len & 64 )
            pos = FT_PIX_FLOOR( pos + ( len >> 1 ) ) + 32;
          else
            pos = FT_PIX_ROUND( pos + ( len >> 1 ) );

          hint->cur_pos = pos - ( len >> 1 );
          hint->cur_len = len;
      }
    }

    psh_hint_set_fitted( hint );

  }
}
