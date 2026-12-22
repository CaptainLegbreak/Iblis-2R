// psh_glyph_interpolate_normal_points from the published source of FreeType 2.9.1 (src/pshinter/pshalgo.c, src/base/ftutil.c, src/base/ftcalc.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2001-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

template <typename T>
inline T* cplusplus_typeof( T*, void* v ) { return static_cast<T*>( v ); }

#define NULL  0
#define PSH_MAX_STRONG_INTERNAL  16
#define PSH_POINT_STRONG      16U
#define psh_point_is_strong( p )    ( (p)->flags2 & PSH_POINT_STRONG )
#define FT_MEM_SET_ERROR( cond )  ( (cond), error != 0 )
#define FT_ASSIGNP( p, val )  (p) = cplusplus_typeof( (p), (val) )
#define FT_ASSIGNP_INNER( p, exp )  FT_ASSIGNP( p, exp )
#define INT_MAX 2147483647
#define FT_INT_MAX    INT_MAX
#define FT_ASSERT( condition )  do { } while ( 0 )
#define ft_memset   memset
#define FT_MEM_SET( dest, byte, count )               \
          ft_memset( dest, byte, (FT_Offset)(count) )
#define FT_MEM_ZERO( dest, count )  FT_MEM_SET( dest, 0, count )
#define FT_MEM_NEW_ARRAY( ptr, count )                              \
          FT_ASSIGNP_INNER( ptr, ft_mem_realloc( memory,            \
                                                 sizeof ( *(ptr) ), \
                                                 0,                 \
                                                 (FT_Long)(count),  \
                                                 NULL,              \
                                                 &error ) )
#define FT_NEW_ARRAY( ptr, count )                           \
          FT_MEM_SET_ERROR( FT_MEM_NEW_ARRAY( ptr, count ) )
#define PSH_POINT_SMOOTH  2U
#define psh_point_is_smooth( p )  ( (p)->flags & PSH_POINT_SMOOTH )
#define PSH_POINT_EXTREMUM    64U
#define psh_point_is_extremum( p )  ( (p)->flags2 & PSH_POINT_EXTREMUM )
#define PSH_POINT_INFLEX  4U
#define psh_point_is_inflex( p )  ( (p)->flags & PSH_POINT_INFLEX )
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
#define PSH_POINT_FITTED      32U
#define psh_point_set_fitted( p )    (p)->flags2 |= PSH_POINT_FITTED
#define FT_MEM_FREE( ptr )                \
          FT_BEGIN_STMNT                  \
            ft_mem_free( memory, (ptr) ); \
            (ptr) = NULL;                 \
          FT_END_STMNT
#define FT_FREE( ptr )  FT_MEM_FREE( ptr )

enum
{
  FT_Err_Ok = 0,
  PSH_DIR_NONE = 4,
  FT_Err_Array_Too_Large = 0xa,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Out_Of_Memory = 0x40
};

typedef unsigned __int64 size_t;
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
typedef signed char FT_Char;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef void* FT_Pointer;
typedef size_t FT_Offset;
typedef struct PSH_GlobalsRec_* PSH_Globals;
typedef struct PSH_DimensionRec_
{
  unsigned char  unk0x000[0xC4]; /* 0x000 */
  FT_Fixed scale_mult;           /* 0x0C4 */
  unsigned char  unk0x0C8[0x4];  /* 0x0C8 */
} PSH_DimensionRec, *PSH_Dimension;
typedef struct PSH_GlobalsRec_
{
  FT_Memory memory;               /* 0x000 */
  PSH_DimensionRec dimension[2];  /* 0x008 */
  unsigned char  unk0x1A0[0x828]; /* 0x1A0 */
} PSH_GlobalsRec;
typedef struct PSH_PointRec_* PSH_Point;
typedef struct PSH_PointRec_
{
  unsigned char  unk0x000[0x18]; /* 0x000 */
  FT_UInt flags;                 /* 0x018 */
  FT_UInt flags2;                /* 0x01C */
  FT_Char dir_in;                /* 0x020 */
  FT_Char dir_out;               /* 0x021 */
  unsigned char  unk0x022[0xE];  /* 0x022 */
  FT_Pos org_u;                  /* 0x030 */
  unsigned char  unk0x034[0x4];  /* 0x034 */
  FT_Pos cur_u;                  /* 0x038 */
  unsigned char  unk0x03C[0x4];  /* 0x03C */
} PSH_PointRec;
typedef struct PSH_GlyphRec_
{
  FT_UInt num_points;            /* 0x000 */
  unsigned char  unk0x004[0x4];  /* 0x004 */
  PSH_Point points;              /* 0x008 */
  unsigned char  unk0x010[0x8];  /* 0x010 */
  FT_Memory memory;              /* 0x018 */
  unsigned char  unk0x020[0x8];  /* 0x020 */
  PSH_Globals globals;           /* 0x028 */
  unsigned char  unk0x030[0xA8]; /* 0x030 */
} PSH_GlyphRec, *PSH_Glyph;

// memset
void* memset(void*, int, size_t);   // 0x0000000141571240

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

static __forceinline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{

  FT_Int64  ab = (FT_Int64)a_ * (FT_Int64)b_;

  /* this requires arithmetic right shift of signed numbers */
  return (FT_Long)( ( ab + 0x8000L - ( ab < 0 ) ) >> 16 );

}

// FT_MulDiv
// 0x00000001409D57E0
static __declspec(noinline) FT_Long sub_00000001409D57E0(FT_Long a_, FT_Long b_, FT_Long c_)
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

// 0x0000000140A00B00
void sub_0000000140A00B00(PSH_Glyph glyph, FT_Int dimension)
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
                             sub_00000001409D57E0( u - before->org_u,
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
