// psh_glyph_init from the published source of FreeType 2.9.1 (src/pshinter/pshalgo.c, src/base/ftutil.c, src/base/ftcalc.c),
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
typedef signed char FT_Char;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef int FT_Error;
typedef void* FT_Pointer;
typedef size_t FT_Offset;
typedef struct PSH_GlobalsRec_* PSH_Globals;
typedef struct PSH_DimensionRec_
{
  unsigned char  unk0x000[0xCC]; /* 0x000 */
} PSH_DimensionRec, *PSH_Dimension;
typedef struct PSH_GlobalsRec_
{
  FT_Memory memory;               /* 0x000 */
  PSH_DimensionRec dimension[2];  /* 0x008 */
  unsigned char  unk0x1A0[0x828]; /* 0x1A0 */
} PSH_GlobalsRec;
typedef struct PS_HintRec_* PS_Hint;
typedef struct PS_HintRec_
{
  unsigned char  unk0x000[0x8]; /* 0x000 */
  FT_UInt flags;                /* 0x008 */
} PS_HintRec;
typedef struct PS_Hint_TableRec_
{
  unsigned char  unk0x000[0x8]; /* 0x000 */
  PS_Hint hints;                /* 0x008 */
} PS_Hint_TableRec, *PS_Hint_Table;
typedef struct PS_MaskRec_
{
  unsigned char  unk0x000[0x18]; /* 0x000 */
} PS_MaskRec, *PS_Mask;
typedef struct PS_Mask_TableRec_
{
  unsigned char  unk0x000[0x8]; /* 0x000 */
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
  unsigned char  unk0x000[0x10]; /* 0x000 */
  FT_UInt flags;                 /* 0x010 */
  unsigned char  unk0x014[0x14]; /* 0x014 */
} PSH_HintRec;
typedef struct PSH_Hint_TableRec_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  PSH_Hint hints;                /* 0x008 */
  unsigned char  unk0x010[0x38]; /* 0x010 */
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
  unsigned char  unk0x038[0x8]; /* 0x038 */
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
  unsigned char  unk0x0C0[0x18];    /* 0x0C0 */
} PSH_GlyphRec, *PSH_Glyph;

// psh_hint_table_init
FT_Error sub_000000014098CD10(PSH_Hint_Table table, PS_Hint_Table hints, PS_Mask_Table hint_masks, PS_Mask_Table counter_masks, FT_Memory memory);   // 0x000000014098CD10
// psh_glyph_compute_inflections
void sub_000000014098D4C0(PSH_Glyph glyph);   // 0x000000014098D4C0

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

// 0x000000014098D670
FT_Error sub_000000014098D670(PSH_Glyph glyph, FT_Outline* outline, PS_Hints ps_hints, PSH_Globals globals)
{
  FT_Error   error;
  FT_Memory  memory;

  /* clear all fields */
  FT_ZERO( glyph );

  memory = glyph->memory = globals->memory;

  /* allocate and setup points + contours arrays */
  if ( FT_NEW_ARRAY( glyph->points,   outline->n_points   ) ||
       FT_NEW_ARRAY( glyph->contours, outline->n_contours ) )
    goto Exit;

  glyph->num_points   = (FT_UInt)outline->n_points;
  glyph->num_contours = (FT_UInt)outline->n_contours;

  {
    FT_UInt      first = 0, next, n;
    PSH_Point    points  = glyph->points;
    PSH_Contour  contour = glyph->contours;

    for ( n = 0; n < glyph->num_contours; n++ )
    {
      FT_UInt    count;
      PSH_Point  point;

      next  = (FT_UInt)outline->contours[n] + 1;
      count = next - first;

      contour->start = points + first;
      contour->count = count;

      if ( count > 0 )
      {
        point = points + first;

        point->prev    = points + next - 1;
        point->contour = contour;

        for ( ; count > 1; count-- )
        {
          point[0].next = point + 1;
          point[1].prev = point;
          point++;
          point->contour = contour;
        }
        point->next = points + first;
      }

      contour++;
      first = next;
    }
  }

  {
    PSH_Point   points = glyph->points;
    PSH_Point   point  = points;
    FT_Vector*  vec    = outline->points;
    FT_UInt     n;

    for ( n = 0; n < glyph->num_points; n++, point++ )
    {
      FT_Int  n_prev = (FT_Int)( point->prev - points );
      FT_Int  n_next = (FT_Int)( point->next - points );
      FT_Pos  dxi, dyi, dxo, dyo;

      if ( !( outline->tags[n] & FT_CURVE_TAG_ON ) )
        point->flags = PSH_POINT_OFF;

      dxi = vec[n].x - vec[n_prev].x;
      dyi = vec[n].y - vec[n_prev].y;

      point->dir_in = (FT_Char)psh_compute_dir( dxi, dyi );

      dxo = vec[n_next].x - vec[n].x;
      dyo = vec[n_next].y - vec[n].y;

      point->dir_out = (FT_Char)psh_compute_dir( dxo, dyo );

      /* detect smooth points */
      if ( point->flags & PSH_POINT_OFF )
        point->flags |= PSH_POINT_SMOOTH;

      else if ( point->dir_in == point->dir_out )
      {
        if ( point->dir_out != PSH_DIR_NONE           ||
             psh_corner_is_flat( dxi, dyi, dxo, dyo ) )
          point->flags |= PSH_POINT_SMOOTH;
      }
    }
  }

  glyph->outline = outline;
  glyph->globals = globals;

  psh_glyph_load_points( glyph, 0 );
  sub_000000014098D4C0( glyph );

  /* now deal with hints tables */
  error = sub_000000014098CD10( &glyph->hint_tables [0],
                               &ps_hints->dimension[0].hints,
                               &ps_hints->dimension[0].masks,
                               nullptr,   // FreeType passes the counter masks here; nothing uses them and the call does not set the register
                               memory );
  if ( error )
    goto Exit;

  error = sub_000000014098CD10( &glyph->hint_tables [1],
                               &ps_hints->dimension[1].hints,
                               &ps_hints->dimension[1].masks,
                               nullptr,   // FreeType passes the counter masks here; nothing uses them and the call does not set the register
                               memory );
  if ( error )
    goto Exit;

Exit:
  return error;
}
