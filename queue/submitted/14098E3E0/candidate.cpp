// ps_hints_apply from the published source of FreeType 2.9.1 (src/pshinter/pshalgo.c, src/base/ftutil.c, src/base/ftcalc.c, src/pshinter/pshglob.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2001-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

template <typename T>
inline T* cplusplus_typeof( T*, void* v ) { return static_cast<T*>( v ); }

#define ft_memset   memset
#define FT_MEM_SET( dest, byte, count )               \
          ft_memset( dest, byte, (FT_Offset)(count) )
#define FT_MEM_ZERO( dest, count )  FT_MEM_SET( dest, 0, count )
#define FT_ZERO( p )  FT_MEM_ZERO( p, sizeof ( *(p) ) )
#define FT_MEM_SET_ERROR( cond )  ( (cond), error != 0 )
#define FT_ASSIGNP( p, val )  (p) = cplusplus_typeof( (p), (val) )
#define FT_ASSIGNP_INNER( p, exp )  FT_ASSIGNP( p, exp )
#define NULL  0
#define INT_MAX 2147483647
#define FT_INT_MAX    INT_MAX
#define FT_ASSERT( condition )  do { } while ( 0 )
#define FT_MEM_NEW_ARRAY( ptr, count )                              \
          FT_ASSIGNP_INNER( ptr, ft_mem_realloc( memory,            \
                                                 sizeof ( *(ptr) ), \
                                                 0,                 \
                                                 (FT_Long)(count),  \
                                                 NULL,              \
                                                 &error ) )
#define FT_NEW_ARRAY( ptr, count )                           \
          FT_MEM_SET_ERROR( FT_MEM_NEW_ARRAY( ptr, count ) )
#define FT_CURVE_TAG_ON            1
#define PSH_POINT_OFF     1U
#define FT_ABS( a )     ( (a) < 0 ? -(a) : (a) )
#define PSH_POINT_SMOOTH  2U
#define FT_HYPOT( x, y )                 \
          ( x = FT_ABS( x ),             \
            y = FT_ABS( y ),             \
            x > y ? x + ( 3 * y >> 3 )   \
                  : y + ( 3 * x >> 3 ) )
#define psh_corner_is_flat      ft_corner_is_flat
#define psh_corner_orientation  ft_corner_orientation
#define PSH_POINT_INFLEX  4U
#define psh_point_set_inflex( p )  (p)->flags |= PSH_POINT_INFLEX
#define FT_UNUSED( arg )  (void)(arg)
#define FT_TRACE( level, varformat )  do { } while ( 0 )
#define FT_TRACE0( varformat )  FT_TRACE( 0, varformat )
#define PSH_HINT_ACTIVE  4U
#define psh_hint_is_active( x )  ( ( (x)->flags & PSH_HINT_ACTIVE ) != 0 )
#define psh_hint_activate( x )    (x)->flags |=  PSH_HINT_ACTIVE
#define FALSE  0
#define FT_TYPEOF( type )
#define FT_PIX_FLOOR( x )     ( (x) & ~FT_TYPEOF( x )63 )
#define FT_PIX_ROUND( x )     FT_PIX_FLOOR( (x) + 32 )
#define TRUE   1
#define FT_BEGIN_STMNT  do {
#define FT_END_STMNT    } while ( 0 )
#define FT_MOVE_SIGN( x, x_unsigned, s ) \
  FT_BEGIN_STMNT                         \
    if ( x < 0 )                         \
    {                                    \
      x_unsigned = 0U - (x_unsigned);    \
      s          = -s;                   \
    }                                    \
  FT_END_STMNT
#define NEG_LONG( a )                                \
          (FT_Long)( (FT_ULong)0 - (FT_ULong)(a) )
#define FT_BOOL( x )  ( (FT_Bool)( x ) )
#define PSH_POINT_EXTREMUM    64U
#define psh_point_set_extremum( p )  (p)->flags2 |= PSH_POINT_EXTREMUM
#define psh_point_is_extremum( p )  ( (p)->flags2 & PSH_POINT_EXTREMUM )
#define PSH_POINT_POSITIVE   128U
#define psh_point_set_positive( p )  (p)->flags2 |= PSH_POINT_POSITIVE
#define PSH_POINT_NEGATIVE   256U
#define psh_point_set_negative( p )  (p)->flags2 |= PSH_POINT_NEGATIVE
#define PSH_HINT_FITTED  8U
#define psh_hint_is_fitted( x )  ( ( (x)->flags & PSH_HINT_FITTED ) != 0 )
#define psh_hint_set_fitted( x )  (x)->flags |=  PSH_HINT_FITTED
#define PSH_BLUE_ALIGN_NONE  0
#define PSH_BLUE_ALIGN_TOP   1
#define PSH_BLUE_ALIGN_BOT   2
#define PSH_DIR_VERTICAL    1
#define PSH_DIR_HORIZONTAL  2
#define PSH_STRONG_THRESHOLD  32
#define PSH_STRONG_THRESHOLD_MAXIMUM  30
#define FT_MIN( a, b )  ( (a) < (b) ? (a) : (b) )
#define psh_hint_deactivate( x )  (x)->flags &= ~PSH_HINT_ACTIVE
#define PSH_POINT_STRONG      16U
#define psh_point_is_strong( p )    ( (p)->flags2 & PSH_POINT_STRONG )
#define PSH_DIR_COMPARE( d1, d2 )   ( (d1) == (d2) || (d1) == -(d2) )
#define psh_point_set_strong( p )    (p)->flags2 |= PSH_POINT_STRONG
#define PSH_POINT_EDGE_MIN   512U
#define PSH_POINT_EDGE_MAX  1024U
#define PSH_POINT_FITTED      32U
#define psh_point_set_fitted( p )    (p)->flags2 |= PSH_POINT_FITTED
#define psh_point_is_edge_min( p )  ( (p)->flags2 & PSH_POINT_EDGE_MIN )
#define psh_point_is_edge_max( p )  ( (p)->flags2 & PSH_POINT_EDGE_MAX )
#define PSH_MAX_STRONG_INTERNAL  16
#define psh_point_is_smooth( p )  ( (p)->flags & PSH_POINT_SMOOTH )
#define psh_point_is_inflex( p )  ( (p)->flags & PSH_POINT_INFLEX )
#define FT_MEM_FREE( ptr )                \
          FT_BEGIN_STMNT                  \
            ft_mem_free( memory, (ptr) ); \
            (ptr) = NULL;                 \
          FT_END_STMNT
#define FT_FREE( ptr )  FT_MEM_FREE( ptr )
#define psh_point_is_fitted( p )    ( (p)->flags2 & PSH_POINT_FITTED )

enum
{
  FT_Err_Ok = 0,
  PSH_DIR_LEFT = -2,
  PSH_DIR_UP = -1,
  PSH_DIR_DOWN = 1,
  PSH_DIR_RIGHT = 2,
  PSH_DIR_NONE = 4,
  FT_Err_Array_Too_Large = 0xa,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Out_Of_Memory = 0x40
};

typedef __int64 FT_Int64;
typedef unsigned __int64 FT_UInt64;
typedef struct FT_MemoryRec_* FT_Memory;
typedef void* (*FT_Alloc_Func)( FT_Memory memory, long size );
typedef void (*FT_Free_Func)( FT_Memory memory, void* block );
typedef void* (*FT_Realloc_Func)( FT_Memory memory, long cur_size, long new_size, void* block );
struct FT_MemoryRec_
{
  unsigned char  unk0x000[0x8]; /* 0x000 */
  FT_Alloc_Func alloc;          /* 0x008 */
  FT_Free_Func free;            /* 0x010 */
  FT_Realloc_Func realloc;      /* 0x018 */
};
typedef signed long FT_Pos;
typedef struct FT_Vector_
{
  FT_Pos x; /* 0x000 */
  FT_Pos y; /* 0x004 */
} FT_Vector;
typedef struct FT_Outline_
{
  short n_contours;             /* 0x000 */
  short n_points;               /* 0x002 */
  unsigned char  unk0x004[0x4]; /* 0x004 */
  FT_Vector* points;            /* 0x008 */
  char* tags;                   /* 0x010 */
  short* contours;              /* 0x018 */
  int flags;                    /* 0x020 */
  unsigned char  unk0x024[0x4]; /* 0x024 */
} FT_Outline;
typedef unsigned __int64 size_t;
typedef unsigned char FT_Bool;
typedef signed char FT_Char;
typedef unsigned char FT_Byte;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef void* FT_Pointer;
typedef size_t FT_Offset;
typedef enum FT_Render_Mode_
  {
    FT_RENDER_MODE_NORMAL = 0,
    FT_RENDER_MODE_LIGHT,
    FT_RENDER_MODE_MONO,
    FT_RENDER_MODE_LCD,
    FT_RENDER_MODE_LCD_V,
    FT_RENDER_MODE_MAX
  } FT_Render_Mode;
typedef struct PSH_GlobalsRec_* PSH_Globals;
typedef struct PSH_WidthRec_
{
  FT_Int org; /* 0x000 */
  FT_Pos cur; /* 0x004 */
  FT_Pos fit; /* 0x008 */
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
  FT_Int blue_fuzz;                /* 0x81C */
  FT_Bool no_overshoots;           /* 0x820 */
  unsigned char  unk0x821[0x3];    /* 0x821 */
} PSH_BluesRec, *PSH_Blues;
typedef struct PSH_GlobalsRec_
{
  FT_Memory memory;              /* 0x000 */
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
typedef struct PS_HintRec_* PS_Hint;
typedef struct PS_HintRec_
{
  FT_Int pos;    /* 0x000 */
  FT_Int len;    /* 0x004 */
  FT_UInt flags; /* 0x008 */
} PS_HintRec;
typedef struct PS_Hint_TableRec_
{
  FT_UInt num_hints; /* 0x000 */
  FT_UInt max_hints; /* 0x004 */
  PS_Hint hints;     /* 0x008 */
} PS_Hint_TableRec, *PS_Hint_Table;
typedef struct PS_MaskRec_
{
  FT_UInt num_bits;             /* 0x000 */
  unsigned char  unk0x004[0x4]; /* 0x004 */
  FT_Byte* bytes;               /* 0x008 */
  FT_UInt end_point;            /* 0x010 */
  unsigned char  unk0x014[0x4]; /* 0x014 */
} PS_MaskRec, *PS_Mask;
typedef struct PS_Mask_TableRec_
{
  FT_UInt num_masks;            /* 0x000 */
  unsigned char  unk0x004[0x4]; /* 0x004 */
  PS_Mask masks;                /* 0x008 */
} PS_Mask_TableRec, *PS_Mask_Table;
typedef struct PS_DimensionRec_
{
  PS_Hint_TableRec hints;    /* 0x000 */
  PS_Mask_TableRec masks;    /* 0x010 */
  PS_Mask_TableRec counters; /* 0x020 */
} PS_DimensionRec, *PS_Dimension;
typedef struct PS_HintsRec_
{
  FT_Memory memory;              /* 0x000 */
  unsigned char  unk0x008[0x10]; /* 0x008 */
  PS_DimensionRec dimension[2];  /* 0x018 */
} PS_HintsRec, *PS_Hints;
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
  FT_Int order;                 /* 0x020 */
  unsigned char  unk0x024[0x4]; /* 0x024 */
} PSH_HintRec;
typedef struct PSH_ZoneRec_
{
  unsigned char  unk0x000[0x10]; /* 0x000 */
} PSH_ZoneRec, *PSH_Zone;
typedef struct PSH_Hint_TableRec_
{
  FT_UInt max_hints;            /* 0x000 */
  FT_UInt num_hints;            /* 0x004 */
  PSH_Hint hints;               /* 0x008 */
  PSH_Hint* sort;               /* 0x010 */
  PSH_Hint* sort_global;        /* 0x018 */
  FT_UInt num_zones;            /* 0x020 */
  unsigned char  unk0x024[0x4]; /* 0x024 */
  PSH_ZoneRec* zones;           /* 0x028 */
  PSH_Zone zone;                /* 0x030 */
  PS_Mask_Table hint_masks;     /* 0x038 */
  unsigned char  unk0x040[0x8]; /* 0x040 */
} PSH_Hint_TableRec, *PSH_Hint_Table;
typedef struct PSH_PointRec_* PSH_Point;
typedef struct PSH_ContourRec_* PSH_Contour;
typedef struct PSH_PointRec_
{
  PSH_Point prev;               /* 0x000 */
  PSH_Point next;               /* 0x008 */
  PSH_Contour contour;          /* 0x010 */
  FT_UInt flags;                /* 0x018 */
  FT_UInt flags2;               /* 0x01C */
  FT_Char dir_in;               /* 0x020 */
  FT_Char dir_out;              /* 0x021 */
  unsigned char  unk0x022[0x6]; /* 0x022 */
  PSH_Hint hint;                /* 0x028 */
  FT_Pos org_u;                 /* 0x030 */
  FT_Pos org_v;                 /* 0x034 */
  FT_Pos cur_u;                 /* 0x038 */
  unsigned char  unk0x03C[0x4]; /* 0x03C */
} PSH_PointRec;
typedef struct PSH_ContourRec_
{
  PSH_Point start;              /* 0x000 */
  FT_UInt count;                /* 0x008 */
  unsigned char  unk0x00C[0x4]; /* 0x00C */
} PSH_ContourRec;
typedef struct PSH_GlyphRec_
{
  FT_UInt num_points;               /* 0x000 */
  FT_UInt num_contours;             /* 0x004 */
  PSH_Point points;                 /* 0x008 */
  PSH_Contour contours;             /* 0x010 */
  FT_Memory memory;                 /* 0x018 */
  FT_Outline* outline;              /* 0x020 */
  PSH_Globals globals;              /* 0x028 */
  PSH_Hint_TableRec hint_tables[2]; /* 0x030 */
  unsigned char  unk0x0C0[0xC];     /* 0x0C0 */
  FT_Bool do_horz_hints;            /* 0x0CC */
  FT_Bool do_vert_hints;            /* 0x0CD */
  FT_Bool do_horz_snapping;         /* 0x0CE */
  FT_Bool do_vert_snapping;         /* 0x0CF */
  FT_Bool do_stem_adjust;           /* 0x0D0 */
  unsigned char  unk0x0D1[0x7];     /* 0x0D1 */
} PSH_GlyphRec, *PSH_Glyph;


static __forceinline void ft_mem_free(FT_Memory memory, const void *P);

static __forceinline void ft_mem_free(FT_Memory memory, const void *P)
{
  if ( P )
    memory->free( memory, (void*)P );
}

static __forceinline FT_Pointer ft_mem_qrealloc(FT_Memory memory, FT_Long item_size, FT_Long cur_count, FT_Long new_count, void* block, FT_Error *p_error)
{
  FT_Error  error = FT_Err_Ok;

  /* Note that we now accept `item_size == 0' as a valid parameter, in
   * order to cover very weird cases where an ALLOC_MULT macro would be
   * called.
   */
  if ( cur_count < 0 || new_count < 0 || item_size < 0 )
  {
    /* may help catch/prevent nasty security issues */
    error = FT_Err_Invalid_Argument;
  }
  else if ( new_count == 0 || item_size == 0 )
  {
    ft_mem_free( memory, block );
    block = NULL;
  }
  else if ( new_count > FT_INT_MAX / item_size )
  {
    error = FT_Err_Array_Too_Large;
  }
  else if ( cur_count == 0 )
  {
    FT_ASSERT( !block );

    block = memory->alloc( memory, new_count * item_size );
    if ( block == NULL )
      error = FT_Err_Out_Of_Memory;
  }
  else
  {
    FT_Pointer  block2;
    FT_Long     cur_size = cur_count * item_size;
    FT_Long     new_size = new_count * item_size;

    block2 = memory->realloc( memory, cur_size, new_size, block );
    if ( !block2 )
      error = FT_Err_Out_Of_Memory;
    else
      block = block2;
  }

  *p_error = error;
  return block;
}

static __forceinline FT_Pointer ft_mem_realloc(FT_Memory memory, FT_Long item_size, FT_Long cur_count, FT_Long new_count, void* block, FT_Error *p_error);

static __forceinline FT_Pointer ft_mem_realloc(FT_Memory memory, FT_Long item_size, FT_Long cur_count, FT_Long new_count, void* block, FT_Error *p_error)
{
  FT_Error  error = FT_Err_Ok;

  block = ft_mem_qrealloc( memory, item_size,
                           cur_count, new_count, block, &error );
  if ( !error && new_count > cur_count )
    FT_MEM_ZERO( (char*)block + cur_count * item_size,
                 ( new_count - cur_count ) * item_size );

  *p_error = error;
  return block;
}

static __forceinline int psh_compute_dir(FT_Pos dx, FT_Pos dy)
{
  FT_Pos  ax, ay;
  int     result = PSH_DIR_NONE;

  ax = FT_ABS( dx );
  ay = FT_ABS( dy );

  if ( ay * 12 < ax )
  {
    /* |dy| <<< |dx|  means a near-horizontal segment */
    result = ( dx >= 0 ) ? PSH_DIR_RIGHT : PSH_DIR_LEFT;
  }
  else if ( ax * 12 < ay )
  {
    /* |dx| <<< |dy|  means a near-vertical segment */
    result = ( dy >= 0 ) ? PSH_DIR_UP : PSH_DIR_DOWN;
  }

  return result;
}

static __forceinline FT_Int ft_corner_is_flat(FT_Pos in_x, FT_Pos in_y, FT_Pos out_x, FT_Pos out_y)
{
  FT_Pos  ax = in_x + out_x;
  FT_Pos  ay = in_y + out_y;

  FT_Pos  d_in, d_out, d_hypot;

  /* The idea of this function is to compare the length of the */
  /* hypotenuse with the `in' and `out' length.  The `corner'  */
  /* represented by `in' and `out' is flat if the hypotenuse's */
  /* length isn't too large.                                   */
  /*                                                           */
  /* This approach has the advantage that the angle between    */
  /* `in' and `out' is not checked.  In case one of the two    */
  /* vectors is `dominant', this is, much larger than the      */
  /* other vector, we thus always have a flat corner.          */
  /*                                                           */
  /*                hypotenuse                                 */
  /*       x---------------------------x                       */
  /*        \                      /                           */
  /*         \                /                                */
  /*      in  \          /  out                                */
  /*           \    /                                          */
  /*            o                                              */
  /*              Point                                        */

  d_in    = FT_HYPOT(  in_x,  in_y );
  d_out   = FT_HYPOT( out_x, out_y );
  d_hypot = FT_HYPOT(    ax,    ay );

  /* now do a simple length comparison: */
  /*                                    */
  /*   d_in + d_out < 17/16 d_hypot     */

  return ( d_in + d_out - d_hypot ) < ( d_hypot >> 4 );
}

static __forceinline void psh_glyph_load_points(PSH_Glyph glyph, FT_Int dimension)
{
  FT_Vector*  vec   = glyph->outline->points;
  PSH_Point   point = glyph->points;
  FT_UInt     count = glyph->num_points;

  for ( ; count > 0; count--, point++, vec++ )
  {
    point->flags2 = 0;
    point->hint   = NULL;
    if ( dimension == 0 )
    {
      point->org_u = vec->x;
      point->org_v = vec->y;
    }
    else
    {
      point->org_u = vec->y;
      point->org_v = vec->x;
    }

  }
}

static __forceinline FT_Int ft_corner_orientation(FT_Pos in_x, FT_Pos in_y, FT_Pos out_x, FT_Pos out_y)
{

  FT_Int64  delta = (FT_Int64)in_x * out_y - (FT_Int64)in_y * out_x;

  return ( delta > 0 ) - ( delta < 0 );

}

// psh_glyph_compute_inflections
// 0x000000014098D4C0
static __declspec(noinline) void sub_000000014098D4C0(PSH_Glyph glyph)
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

static __forceinline FT_Int psh_hint_overlap(PSH_Hint hint1, PSH_Hint hint2)
{
  return hint1->org_pos + hint1->org_len >= hint2->org_pos &&
         hint2->org_pos + hint2->org_len >= hint1->org_pos;
}

// psh_hint_table_record
// 0x000000014098CC70
static __declspec(noinline) void sub_000000014098CC70(PSH_Hint_Table table, FT_UInt idx)
{
  PSH_Hint  hint = table->hints + idx;

  if ( idx >= table->max_hints )
  {
    FT_TRACE0(( "sub_000000014098CC70: invalid hint index %d\n", idx ));
    return;
  }

  /* ignore active hints */
  if ( psh_hint_is_active( hint ) )
    return;

  psh_hint_activate( hint );

  /* now scan the current active hint set to check */
  /* whether `hint' overlaps with another hint     */
  {
    PSH_Hint*  sorted = table->sort_global;
    FT_UInt    count  = table->num_hints;
    PSH_Hint   hint2;

    hint->parent = NULL;
    for ( ; count > 0; count--, sorted++ )
    {
      hint2 = sorted[0];

      if ( psh_hint_overlap( hint, hint2 ) )
      {
        hint->parent = hint2;
        break;
      }
    }
  }

  if ( table->num_hints < table->max_hints )
    table->sort_global[table->num_hints++] = hint;
  else
    FT_TRACE0(( "sub_000000014098CC70: too many sorted hints!  BUG!\n" ));
}

static __forceinline void psh_hint_table_record_mask(PSH_Hint_Table table, PS_Mask hint_mask)
{
  FT_Int    mask = 0, val = 0;
  FT_Byte*  cursor = hint_mask->bytes;
  FT_UInt   idx, limit;

  limit = hint_mask->num_bits;

  for ( idx = 0; idx < limit; idx++ )
  {
    if ( mask == 0 )
    {
      val  = *cursor++;
      mask = 0x80;
    }

    if ( val & mask )
      sub_000000014098CC70( table, idx );

    mask >>= 1;
  }
}

// psh_hint_table_init
// 0x000000014098CD10
static __declspec(noinline) FT_Error sub_000000014098CD10(PSH_Hint_Table table, PS_Hint_Table hints, PS_Mask_Table hint_masks, PS_Mask_Table counter_masks, FT_Memory memory)
{
  FT_UInt   count;
  FT_Error  error;

  FT_UNUSED( counter_masks );

  count = hints->num_hints;

  /* allocate our tables */
  if ( FT_NEW_ARRAY( table->sort,  2 * count     ) ||
       FT_NEW_ARRAY( table->hints,     count     ) ||
       FT_NEW_ARRAY( table->zones, 2 * count + 1 ) )
    goto Exit;

  table->max_hints   = count;
  table->sort_global = table->sort + count;
  table->num_hints   = 0;
  table->num_zones   = 0;
  table->zone        = NULL;

  /* initialize the `table->hints' array */
  {
    PSH_Hint  write = table->hints;
    PS_Hint   read  = hints->hints;

    for ( ; count > 0; count--, write++, read++ )
    {
      write->org_pos = read->pos;
      write->org_len = read->len;
      write->flags   = read->flags;
    }
  }

  /* we now need to determine the initial `parent' stems; first  */
  /* activate the hints that are given by the initial hint masks */
  if ( hint_masks )
  {
    PS_Mask  mask = hint_masks->masks;

    count             = hint_masks->num_masks;
    table->hint_masks = hint_masks;

    for ( ; count > 0; count--, mask++ )
      psh_hint_table_record_mask( table, mask );
  }

  /* finally, do a linear parse in case some hints were left alone */
  if ( table->num_hints != table->max_hints )
  {
    FT_UInt  idx;

    FT_TRACE0(( "sub_000000014098CD10: missing/incorrect hint masks\n" ));

    count = table->max_hints;
    for ( idx = 0; idx < count; idx++ )
      sub_000000014098CC70( table, idx );
  }

Exit:
  return error;
}

// psh_glyph_init
FT_Error sub_000000014098D670(PSH_Glyph glyph, FT_Outline* outline, PS_Hints ps_hints, PSH_Globals globals);   // 0x000000014098D670
// iblis: differs PSH_Globals is a pointer to the same record in both units; this one names the record


static __forceinline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{

  FT_Int64  ab = (FT_Int64)a_ * (FT_Int64)b_;

  /* this requires arithmetic right shift of signed numbers */
  return (FT_Long)( ( ab + 0x8000L - ( ab < 0 ) ) >> 16 );

}

// FT_MulDiv
// 0x0000000140962BD0
static __declspec(noinline) FT_Long sub_0000000140962BD0(FT_Long a_, FT_Long b_, FT_Long c_)
{
  FT_Int     s = 1;
  FT_UInt64  a, b, c, d;
  FT_Long    d_;

  a = (FT_UInt64)a_;
  b = (FT_UInt64)b_;
  c = (FT_UInt64)c_;

  FT_MOVE_SIGN( a_, a, s );
  FT_MOVE_SIGN( b_, b, s );
  FT_MOVE_SIGN( c_, c, s );

  d = c > 0 ? ( a * b + ( c >> 1 ) ) / c
            : 0x7FFFFFFFUL;

  d_ = (FT_Long)d;

  return s < 0 ? NEG_LONG( d_ ) : d_;
}

// psh_globals_scale_widths
// 0x000000014098EB30
static __declspec(noinline) void sub_000000014098EB30(PSH_Globals globals, FT_UInt direction)
{
  PSH_Dimension  dim   = &globals->dimension[direction];
  PSH_Widths     stdw  = &dim->stdw;
  FT_UInt        count = stdw->count;
  PSH_Width      width = stdw->widths;
  PSH_Width      stand = width;               /* standard width/height */
  FT_Fixed       scale = dim->scale_mult;

  if ( count > 0 )
  {
    width->cur = FT_MulFix( width->org, scale );
    width->fit = FT_PIX_ROUND( width->cur );

    width++;
    count--;

    for ( ; count > 0; count--, width++ )
    {
      FT_Pos  w, dist;

      w    = FT_MulFix( width->org, scale );
      dist = w - stand->cur;

      if ( dist < 0 )
        dist = -dist;

      if ( dist < 128 )
        w = stand->cur;

      width->cur = w;
      width->fit = FT_PIX_ROUND( w );
    }
  }
}

// psh_blues_scale_zones
// 0x000000014098EEC0
static __declspec(noinline) void sub_000000014098EEC0(PSH_Blues blues, FT_Fixed scale, FT_Pos delta)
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

static __forceinline void psh_globals_set_scale(PSH_Globals globals, FT_Fixed x_scale, FT_Fixed y_scale, FT_Fixed x_delta, FT_Fixed y_delta)
{
  PSH_Dimension  dim;

  dim = &globals->dimension[0];
  if ( x_scale != dim->scale_mult  ||
       x_delta != dim->scale_delta )
  {
    dim->scale_mult  = x_scale;
    dim->scale_delta = x_delta;

    sub_000000014098EB30( globals, 0 );
  }

  dim = &globals->dimension[1];
  if ( y_scale != dim->scale_mult  ||
       y_delta != dim->scale_delta )
  {
    dim->scale_mult  = y_scale;
    dim->scale_delta = y_delta;

    sub_000000014098EB30( globals, 1 );
    sub_000000014098EEC0( &globals->blues, y_scale, y_delta );
  }
}

static __forceinline void psh_glyph_compute_extrema(PSH_Glyph glyph)
{
  FT_UInt  n;

  /* first of all, compute all local extrema */
  for ( n = 0; n < glyph->num_contours; n++ )
  {
    PSH_Point  first = glyph->contours[n].start;
    PSH_Point  point, before, after;

    if ( glyph->contours[n].count == 0 )
      continue;

    point  = first;
    before = point;

    do
    {
      before = before->prev;
      if ( before == first )
        goto Skip;

    } while ( before->org_u == point->org_u );

    first = point = before->next;

    for (;;)
    {
      after = point;
      do
      {
        after = after->next;
        if ( after == first )
          goto Next;

      } while ( after->org_u == point->org_u );

      if ( before->org_u < point->org_u )
      {
        if ( after->org_u < point->org_u )
        {
          /* local maximum */
          goto Extremum;
        }
      }
      else /* before->org_u > point->org_u */
      {
        if ( after->org_u > point->org_u )
        {
          /* local minimum */
        Extremum:
          do
          {
            psh_point_set_extremum( point );
            point = point->next;

          } while ( point != after );
        }
      }

      before = after->prev;
      point  = after;

    } /* for  */

  Next:
    ;
  }

  /* for each extremum, determine its direction along the */
  /* orthogonal axis                                      */
  for ( n = 0; n < glyph->num_points; n++ )
  {
    PSH_Point  point, before, after;

    point  = &glyph->points[n];
    before = point;
    after  = point;

    if ( psh_point_is_extremum( point ) )
    {
      do
      {
        before = before->prev;
        if ( before == point )
          goto Skip;

      } while ( before->org_v == point->org_v );

      do
      {
        after = after->next;
        if ( after == point )
          goto Skip;

      } while ( after->org_v == point->org_v );
    }

    if ( before->org_v < point->org_v &&
         after->org_v  > point->org_v )
    {
      psh_point_set_positive( point );
    }
    else if ( before->org_v > point->org_v &&
              after->org_v  < point->org_v )
    {
      psh_point_set_negative( point );
    }

  Skip:
    ;
  }
}

static __forceinline void psh_blues_snap_stem(PSH_Blues blues, FT_Int stem_top, FT_Int stem_bot, PSH_Alignment alignment)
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

static __forceinline FT_Pos psh_dimension_quantize_len(PSH_Dimension dim, FT_Pos len, FT_Bool do_snapping)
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

static __forceinline FT_Fixed psh_hint_snap_stem_side_delta(FT_Fixed pos, FT_Fixed len)
{
  FT_Fixed  delta1 = FT_PIX_ROUND( pos ) - pos;
  FT_Fixed  delta2 = FT_PIX_ROUND( pos + len ) - pos - len;

  if ( FT_ABS( delta1 ) <= FT_ABS( delta2 ) )
    return delta1;
  else
    return delta2;
}

// psh_hint_align
// 0x000000014098D060
static __declspec(noinline) void sub_000000014098D060(PSH_Hint hint, PSH_Globals globals, FT_Int dimension, PSH_Glyph glyph)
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
            sub_000000014098D060( parent, globals, dimension, glyph );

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

static __forceinline void psh_hint_table_align_hints(PSH_Hint_Table table, PSH_Globals globals, FT_Int dimension, PSH_Glyph glyph)
{
  PSH_Hint       hint;
  FT_UInt        count;

  hint  = table->hints;
  count = table->max_hints;

  for ( ; count > 0; count--, hint++ )
    sub_000000014098D060( hint, globals, dimension, glyph );
}

static __forceinline FT_Long FT_DivFix(FT_Long a_, FT_Long b_)
{
  FT_Int     s = 1;
  FT_UInt64  a, b, q;
  FT_Long    q_;

  a = (FT_UInt64)a_;
  b = (FT_UInt64)b_;

  FT_MOVE_SIGN( a_, a, s );
  FT_MOVE_SIGN( b_, b, s );

  q = b > 0 ? ( ( a << 16 ) + ( b >> 1 ) ) / b
            : 0x7FFFFFFFUL;

  q_ = (FT_Long)q;

  return s < 0 ? NEG_LONG( q_ ) : q_;
}

static __forceinline void psh_hint_table_deactivate(PSH_Hint_Table table)
{
  FT_UInt   count = table->max_hints;
  PSH_Hint  hint  = table->hints;

  for ( ; count > 0; count--, hint++ )
  {
    psh_hint_deactivate( hint );
    hint->order = -1;
  }
}

// psh_hint_table_activate_mask
// 0x000000014098CF60
static __declspec(noinline) void sub_000000014098CF60(PSH_Hint_Table table, PS_Mask hint_mask)
{
  FT_Int    mask = 0, val = 0;
  FT_Byte*  cursor = hint_mask->bytes;
  FT_UInt   idx, limit, count;

  limit = hint_mask->num_bits;
  count = 0;

  psh_hint_table_deactivate( table );

  for ( idx = 0; idx < limit; idx++ )
  {
    if ( mask == 0 )
    {
      val  = *cursor++;
      mask = 0x80;
    }

    if ( val & mask )
    {
      PSH_Hint  hint = &table->hints[idx];

      if ( !psh_hint_is_active( hint ) )
      {
        FT_UInt     count2;

        count2 = 0;

        if ( count2 == 0 )
        {
          psh_hint_activate( hint );
          if ( count < table->max_hints )
            table->sort[count++] = hint;
          else
            FT_TRACE0(( "psh_hint_tableactivate_mask:"
                        " too many active hints\n" ));
        }
      }
    }

    mask >>= 1;
  }
  table->num_hints = count;

  /* now, sort the hints; they are guaranteed to not overlap */
  /* so we can compare their "org_pos" field directly        */
  {
    FT_Int     i1, i2;
    PSH_Hint   hint1, hint2;
    PSH_Hint*  sort = table->sort;

    /* a simple bubble sort will do, since in 99% of cases, the hints */
    /* will be already sorted -- and the sort will be linear          */
    for ( i1 = 1; i1 < (FT_Int)count; i1++ )
    {
      hint1 = sort[i1];
      for ( i2 = i1 - 1; i2 >= 0; i2-- )
      {
        hint2 = sort[i2];

        if ( hint2->org_pos < hint1->org_pos )
          break;

        sort[i2 + 1] = hint2;
        sort[i2]     = hint1;
      }
    }
  }
}

// psh_hint_table_find_strong_points
// 0x000000014098DAF0
static __declspec(noinline) void sub_000000014098DAF0(PSH_Hint_Table table, PSH_Point point, FT_UInt count, FT_Int threshold, FT_Int major_dir)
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

// psh_glyph_find_strong_points
// 0x000000014098DD10
static __declspec(noinline) void sub_000000014098DD10(PSH_Glyph glyph, FT_Int dimension)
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

        sub_000000014098CF60( table, mask );

        sub_000000014098DAF0( table, point, count,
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

    sub_000000014098CF60( table, table->hint_masks->masks );

    sub_000000014098DAF0( table, point, count,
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

static __forceinline void psh_glyph_find_blue_points(PSH_Blues blues, PSH_Glyph glyph)
{
  PSH_Blue_Table  table;
  PSH_Blue_Zone   zone;
  FT_UInt         glyph_count = glyph->num_points;
  FT_UInt         blue_count;
  PSH_Point       point = glyph->points;

  for ( ; glyph_count > 0; glyph_count--, point++ )
  {
    FT_Pos  y;

    /* check tangents */
    if ( !PSH_DIR_COMPARE( point->dir_in,  PSH_DIR_HORIZONTAL ) &&
         !PSH_DIR_COMPARE( point->dir_out, PSH_DIR_HORIZONTAL ) )
      continue;

    /* skip strong points */
    if ( psh_point_is_strong( point ) )
      continue;

    y = point->org_u;

    /* look up top zones */
    table      = &blues->normal_top;
    blue_count = table->count;
    zone       = table->zones;

    for ( ; blue_count > 0; blue_count--, zone++ )
    {
      FT_Pos  delta = y - zone->org_bottom;

      if ( delta < -blues->blue_fuzz )
        break;

      if ( y <= zone->org_top + blues->blue_fuzz )
        if ( blues->no_overshoots || delta <= blues->blue_threshold )
        {
          point->cur_u = zone->cur_bottom;
          psh_point_set_strong( point );
          psh_point_set_fitted( point );
        }
    }

    /* look up bottom zones */
    table      = &blues->normal_bottom;
    blue_count = table->count;
    zone       = table->zones + blue_count - 1;

    for ( ; blue_count > 0; blue_count--, zone-- )
    {
      FT_Pos  delta = zone->org_top - y;

      if ( delta < -blues->blue_fuzz )
        break;

      if ( y >= zone->org_bottom - blues->blue_fuzz )
        if ( blues->no_overshoots || delta < blues->blue_threshold )
        {
          point->cur_u = zone->cur_top;
          psh_point_set_strong( point );
          psh_point_set_fitted( point );
        }
    }
  }
}

static __forceinline void psh_glyph_interpolate_strong_points(PSH_Glyph glyph, FT_Int dimension)
{
  PSH_Dimension  dim   = &glyph->globals->dimension[dimension];
  FT_Fixed       scale = dim->scale_mult;

  FT_UInt        count = glyph->num_points;
  PSH_Point      point = glyph->points;

  for ( ; count > 0; count--, point++ )
  {
    PSH_Hint  hint = point->hint;

    if ( hint )
    {
      FT_Pos  delta;

      if ( psh_point_is_edge_min( point ) )
        point->cur_u = hint->cur_pos;

      else if ( psh_point_is_edge_max( point ) )
        point->cur_u = hint->cur_pos + hint->cur_len;

      else
      {
        delta = point->org_u - hint->org_pos;

        if ( delta <= 0 )
          point->cur_u = hint->cur_pos + FT_MulFix( delta, scale );

        else if ( delta >= hint->org_len )
          point->cur_u = hint->cur_pos + hint->cur_len +
                           FT_MulFix( delta - hint->org_len, scale );

        else /* hint->org_len > 0 */
          point->cur_u = hint->cur_pos +
                           sub_0000000140962BD0( delta, hint->cur_len,
                                      hint->org_len );
      }
      psh_point_set_fitted( point );
    }
  }
}

// psh_glyph_interpolate_normal_points
// 0x000000014098DEF0
static __declspec(noinline) void sub_000000014098DEF0(PSH_Glyph glyph, FT_Int dimension)
{

  /* first technique: a point is strong if it is a local extremum */

  PSH_Dimension  dim    = &glyph->globals->dimension[dimension];
  FT_Fixed       scale  = dim->scale_mult;
  FT_Memory      memory = glyph->memory;

  PSH_Point*     strongs     = NULL;
  PSH_Point      strongs_0[PSH_MAX_STRONG_INTERNAL];
  FT_UInt        num_strongs = 0;

  PSH_Point      points = glyph->points;
  PSH_Point      points_end = points + glyph->num_points;
  PSH_Point      point;

  /* first count the number of strong points */
  for ( point = points; point < points_end; point++ )
  {
    if ( psh_point_is_strong( point ) )
      num_strongs++;
  }

  if ( num_strongs == 0 )  /* nothing to do here */
    return;

  /* allocate an array to store a list of points, */
  /* stored in increasing org_u order             */
  if ( num_strongs <= PSH_MAX_STRONG_INTERNAL )
    strongs = strongs_0;
  else
  {
    FT_Error  error;

    if ( FT_NEW_ARRAY( strongs, num_strongs ) )
      return;
  }

  num_strongs = 0;
  for ( point = points; point < points_end; point++ )
  {
    PSH_Point*  insert;

    if ( !psh_point_is_strong( point ) )
      continue;

    for ( insert = strongs + num_strongs; insert > strongs; insert-- )
    {
      if ( insert[-1]->org_u <= point->org_u )
        break;

      insert[0] = insert[-1];
    }
    insert[0] = point;
    num_strongs++;
  }

  /* now try to interpolate all normal points */
  for ( point = points; point < points_end; point++ )
  {
    if ( psh_point_is_strong( point ) )
      continue;

    /* sometimes, some local extrema are smooth points */
    if ( psh_point_is_smooth( point ) )
    {
      if ( point->dir_in == PSH_DIR_NONE   ||
           point->dir_in != point->dir_out )
        continue;

      if ( !psh_point_is_extremum( point ) &&
           !psh_point_is_inflex( point )   )
        continue;

      point->flags &= ~PSH_POINT_SMOOTH;
    }

    /* find best enclosing point coordinates then interpolate */
    {
      PSH_Point   before, after;
      FT_UInt     nn;

      for ( nn = 0; nn < num_strongs; nn++ )
        if ( strongs[nn]->org_u > point->org_u )
          break;

      if ( nn == 0 )  /* point before the first strong point */
      {
        after = strongs[0];

        point->cur_u = after->cur_u +
                         FT_MulFix( point->org_u - after->org_u,
                                    scale );
      }
      else
      {
        before = strongs[nn - 1];

        for ( nn = num_strongs; nn > 0; nn-- )
          if ( strongs[nn - 1]->org_u < point->org_u )
            break;

        if ( nn == num_strongs )  /* point is after last strong point */
        {
          before = strongs[nn - 1];

          point->cur_u = before->cur_u +
                           FT_MulFix( point->org_u - before->org_u,
                                      scale );
        }
        else
        {
          FT_Pos  u;

          after = strongs[nn];

          /* now interpolate point between before and after */
          u = point->org_u;

          if ( u == before->org_u )
            point->cur_u = before->cur_u;

          else if ( u == after->org_u )
            point->cur_u = after->cur_u;

          else
            point->cur_u = before->cur_u +
                             sub_0000000140962BD0( u - before->org_u,
                                        after->cur_u - before->cur_u,
                                        after->org_u - before->org_u );
        }
      }
      psh_point_set_fitted( point );
    }
  }

  if ( strongs != strongs_0 )
    FT_FREE( strongs );

}

// psh_glyph_interpolate_other_points
// 0x000000014098E190
static __declspec(noinline) void sub_000000014098E190(PSH_Glyph glyph, FT_Int dimension)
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

static __forceinline void psh_glyph_save_points(PSH_Glyph glyph, FT_Int dimension)
{
  FT_UInt     n;
  PSH_Point   point = glyph->points;
  FT_Vector*  vec   = glyph->outline->points;
  char*       tags  = glyph->outline->tags;

  for ( n = 0; n < glyph->num_points; n++ )
  {
    if ( dimension == 0 )
      vec[n].x = point->cur_u;
    else
      vec[n].y = point->cur_u;

    if ( psh_point_is_strong( point ) )
      tags[n] |= (char)( ( dimension == 0 ) ? 32 : 64 );

    point++;
  }
}

// psh_hint_table_done
// 0x000000014098CC00
static __declspec(noinline) void sub_000000014098CC00(PSH_Hint_Table table, FT_Memory memory)
{
  FT_FREE( table->zones );
  table->num_zones = 0;
  table->zone      = NULL;

  FT_FREE( table->sort );
  FT_FREE( table->hints );
  table->num_hints   = 0;
  table->max_hints   = 0;
  table->sort_global = NULL;
}

static __forceinline void psh_glyph_done(PSH_Glyph glyph)
{
  FT_Memory  memory = glyph->memory;

  sub_000000014098CC00( &glyph->hint_tables[1], memory );
  sub_000000014098CC00( &glyph->hint_tables[0], memory );

  FT_FREE( glyph->points );
  FT_FREE( glyph->contours );

  glyph->num_points   = 0;
  glyph->num_contours = 0;

  glyph->memory = NULL;
}

// 0x000000014098E3E0
FT_Error sub_000000014098E3E0(PS_Hints ps_hints, FT_Outline* outline, PSH_Globals globals, FT_Render_Mode hint_mode)
{
  PSH_GlyphRec  glyphrec;
  PSH_Glyph     glyph = &glyphrec;
  FT_Error      error;
  FT_Int        dimension;

  /* something to do? */
  if ( outline->n_points == 0 || outline->n_contours == 0 )
    return FT_Err_Ok;

  error = sub_000000014098D670( glyph, outline, ps_hints, globals );
  if ( error )
    goto Exit;

  /* try to optimize the y_scale so that the top of non-capital letters
   * is aligned on a pixel boundary whenever possible
   */
  {
    PSH_Dimension  dim_x = &glyph->globals->dimension[0];
    PSH_Dimension  dim_y = &glyph->globals->dimension[1];

    FT_Fixed  x_scale = dim_x->scale_mult;
    FT_Fixed  y_scale = dim_y->scale_mult;

    FT_Fixed  old_x_scale = x_scale;
    FT_Fixed  old_y_scale = y_scale;

    FT_Fixed  scaled;
    FT_Fixed  fitted;

    FT_Bool  rescale = FALSE;

    scaled = FT_MulFix( globals->blues.normal_top.zones->org_ref, y_scale );
    fitted = FT_PIX_ROUND( scaled );

    if ( fitted != 0 && scaled != fitted )
    {
      rescale = TRUE;

      y_scale = sub_0000000140962BD0( y_scale, fitted, scaled );

      if ( fitted < scaled )
        x_scale -= x_scale / 50;

      psh_globals_set_scale( glyph->globals, x_scale, y_scale, 0, 0 );
    }

    glyph->do_horz_hints = 1;
    glyph->do_vert_hints = 1;

    glyph->do_horz_snapping = FT_BOOL( hint_mode == FT_RENDER_MODE_MONO ||
                                       hint_mode == FT_RENDER_MODE_LCD  );

    glyph->do_vert_snapping = FT_BOOL( hint_mode == FT_RENDER_MODE_MONO  ||
                                       hint_mode == FT_RENDER_MODE_LCD_V );

    glyph->do_stem_adjust   = FT_BOOL( hint_mode != FT_RENDER_MODE_LIGHT );

    for ( dimension = 0; dimension < 2; dimension++ )
    {
      /* load outline coordinates into glyph */
      psh_glyph_load_points( glyph, dimension );

      /* compute local extrema */
      psh_glyph_compute_extrema( glyph );

      /* compute aligned stem/hints positions */
      psh_hint_table_align_hints( &glyph->hint_tables[dimension],
                                  glyph->globals,
                                  dimension,
                                  glyph );

      /* find strong points, align them, then interpolate others */
      sub_000000014098DD10( glyph, dimension );
      if ( dimension == 1 )
        psh_glyph_find_blue_points( &globals->blues, glyph );
      psh_glyph_interpolate_strong_points( glyph, dimension );
      sub_000000014098DEF0( glyph, dimension );
      sub_000000014098E190( glyph, dimension );

      /* save hinted coordinates back to outline */
      psh_glyph_save_points( glyph, dimension );

      if ( rescale )
        psh_globals_set_scale( glyph->globals,
                               old_x_scale, old_y_scale, 0, 0 );
    }
  }

Exit:

  psh_glyph_done( glyph );

  return error;
}
