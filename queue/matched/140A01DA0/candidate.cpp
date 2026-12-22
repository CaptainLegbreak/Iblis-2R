// psh_globals_new from the published source of FreeType 2.9.1 (src/pshinter/pshglob.c, src/base/ftutil.c, src/base/ftcalc.c),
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
#define FT_MEM_SET_ERROR( cond )  ( (cond), error != 0 )
#define FT_ASSIGNP( p, val )  (p) = cplusplus_typeof( (p), (val) )
#define FT_ASSIGNP_INNER( p, exp )  FT_ASSIGNP( p, exp )
#define ft_memset   memset
#define FT_MEM_SET( dest, byte, count )               \
          ft_memset( dest, byte, (FT_Offset)(count) )
#define FT_MEM_ZERO( dest, count )  FT_MEM_SET( dest, 0, count )
#define FT_MEM_ALLOC( ptr, size )                               \
          FT_ASSIGNP_INNER( ptr, ft_mem_alloc( memory,          \
                                               (FT_Long)(size), \
                                               &error ) )
#define FT_MEM_NEW( ptr )                        \
          FT_MEM_ALLOC( ptr, sizeof ( *(ptr) ) )
#define FT_NEW( ptr )  FT_MEM_SET_ERROR( FT_MEM_NEW( ptr ) )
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

enum
{
  FT_Err_Ok = 0,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Out_Of_Memory = 0x40
};

typedef unsigned __int64 size_t;
typedef unsigned __int64 FT_UInt64;
typedef struct FT_MemoryRec_* FT_Memory;
typedef void* (*FT_Alloc_Func)( FT_Memory memory, long size );
struct FT_MemoryRec_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  FT_Alloc_Func alloc;           /* 0x008 */
  unsigned char  unk0x010[0x10]; /* 0x010 */
};
typedef unsigned char FT_Byte;
typedef signed short FT_Short;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef void* FT_Pointer;
typedef size_t FT_Offset;
typedef struct PS_PrivateRec_
{
  unsigned char  unk0x000[0x8];    /* 0x000 */
  FT_Byte num_blue_values;         /* 0x008 */
  FT_Byte num_other_blues;         /* 0x009 */
  FT_Byte num_family_blues;        /* 0x00A */
  FT_Byte num_family_other_blues;  /* 0x00B */
  FT_Short blue_values[14];        /* 0x00C */
  FT_Short other_blues[10];        /* 0x028 */
  FT_Short family_blues [14];      /* 0x03C */
  FT_Short family_other_blues[10]; /* 0x058 */
  FT_Fixed blue_scale;             /* 0x06C */
  FT_Int blue_shift;               /* 0x070 */
  FT_Int blue_fuzz;                /* 0x074 */
  FT_UShort standard_width[1];     /* 0x078 */
  FT_UShort standard_height[1];    /* 0x07A */
  FT_Byte num_snap_widths;         /* 0x07C */
  FT_Byte num_snap_heights;        /* 0x07D */
  unsigned char  unk0x07E[0x2];    /* 0x07E */
  FT_Short snap_widths [13];       /* 0x080 */
  FT_Short snap_heights[13];       /* 0x09A */
  unsigned char  unk0x0B4[0x10];   /* 0x0B4 */
} PS_PrivateRec;
typedef PS_PrivateRec T1_Private;
typedef struct PSH_GlobalsRec_* PSH_Globals;
typedef struct PSH_WidthRec_
{
  FT_Int org;                   /* 0x000 */
  unsigned char  unk0x004[0x8]; /* 0x004 */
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
typedef struct PSH_BluesRec_
{
  unsigned char  unk0x000[0x810]; /* 0x000 */
  FT_Fixed blue_scale;            /* 0x810 */
  FT_Int blue_shift;              /* 0x814 */
  unsigned char  unk0x818[0x4];   /* 0x818 */
  FT_Int blue_fuzz;               /* 0x81C */
  unsigned char  unk0x820[0x4];   /* 0x820 */
} PSH_BluesRec, *PSH_Blues;
typedef struct PSH_GlobalsRec_
{
  FT_Memory memory;              /* 0x000 */
  PSH_DimensionRec dimension[2]; /* 0x008 */
  PSH_BluesRec blues;            /* 0x1A0 */
  unsigned char  unk0x9C4[0x4];  /* 0x9C4 */
} PSH_GlobalsRec;

// psh_blues_set_zones
void sub_0000000140A01950(PSH_Blues target, FT_UInt count, FT_Short* blues, FT_UInt count_others, FT_Short* other_blues, FT_Int fuzz, FT_Int family);   // 0x0000000140A01950
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

static __forceinline FT_Pointer ft_mem_qalloc(FT_Memory memory, FT_Long size, FT_Error *p_error)
{
  FT_Error    error = FT_Err_Ok;
  FT_Pointer  block = NULL;

  if ( size > 0 )
  {
    block = memory->alloc( memory, size );
    if ( !block )
      error = FT_Err_Out_Of_Memory;
  }
  else if ( size < 0 )
  {
    /* may help catch/prevent security issues */
    error = FT_Err_Invalid_Argument;
  }

  *p_error = error;
  return block;
}

static __forceinline FT_Pointer ft_mem_alloc(FT_Memory memory, FT_Long size, FT_Error *p_error)
{
  FT_Error    error;
  FT_Pointer  block = ft_mem_qalloc( memory, size, &error );

  if ( !error && size > 0 )
    FT_MEM_ZERO( block, size );

  *p_error = error;
  return block;
}

static __forceinline FT_Short psh_calc_max_height(FT_UInt num, const FT_Short* values, FT_Short cur_max)
{
  FT_UInt  count;

  for ( count = 0; count < num; count += 2 )
  {
    FT_Short  cur_height = values[count + 1] - values[count];

    if ( cur_height > cur_max )
      cur_max = cur_height;
  }

  return cur_max;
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

// 0x0000000140A01DA0
FT_Error sub_0000000140A01DA0(FT_Memory memory, T1_Private* priv, PSH_Globals *aglobals)
{
  PSH_Globals  globals = NULL;
  FT_Error     error;

  if ( !FT_NEW( globals ) )
  {
    FT_UInt    count;
    FT_Short*  read;

    globals->memory = memory;

    /* copy standard widths */
    {
      PSH_Dimension  dim   = &globals->dimension[1];
      PSH_Width      write = dim->stdw.widths;

      write->org = priv->standard_width[0];
      write++;

      read = priv->snap_widths;
      for ( count = priv->num_snap_widths; count > 0; count-- )
      {
        write->org = *read;
        write++;
        read++;
      }

      dim->stdw.count = priv->num_snap_widths + 1;
    }

    /* copy standard heights */
    {
      PSH_Dimension  dim = &globals->dimension[0];
      PSH_Width      write = dim->stdw.widths;

      write->org = priv->standard_height[0];
      write++;
      read = priv->snap_heights;
      for ( count = priv->num_snap_heights; count > 0; count-- )
      {
        write->org = *read;
        write++;
        read++;
      }

      dim->stdw.count = priv->num_snap_heights + 1;
    }

    /* copy blue zones */
    sub_0000000140A01950( &globals->blues, priv->num_blue_values,
                         priv->blue_values, priv->num_other_blues,
                         priv->other_blues, priv->blue_fuzz, 0 );

    sub_0000000140A01950( &globals->blues, priv->num_family_blues,
                         priv->family_blues, priv->num_family_other_blues,
                         priv->family_other_blues, priv->blue_fuzz, 1 );

    /* limit the BlueScale value to `1 / max_of_blue_zone_heights' */
    {
      FT_Fixed  max_scale;
      FT_Short  max_height = 1;

      max_height = psh_calc_max_height( priv->num_blue_values,
                                        priv->blue_values,
                                        max_height );
      max_height = psh_calc_max_height( priv->num_other_blues,
                                        priv->other_blues,
                                        max_height );
      max_height = psh_calc_max_height( priv->num_family_blues,
                                        priv->family_blues,
                                        max_height );
      max_height = psh_calc_max_height( priv->num_family_other_blues,
                                        priv->family_other_blues,
                                        max_height );

      /* BlueScale is scaled 1000 times */
      max_scale = FT_DivFix( 1000, max_height );
      globals->blues.blue_scale = priv->blue_scale < max_scale
                                    ? priv->blue_scale
                                    : max_scale;
    }

    globals->blues.blue_shift = priv->blue_shift;
    globals->blues.blue_fuzz  = priv->blue_fuzz;

    globals->dimension[0].scale_mult  = 0;
    globals->dimension[0].scale_delta = 0;
    globals->dimension[1].scale_mult  = 0;
    globals->dimension[1].scale_delta = 0;

  }

  *aglobals = globals;
  return error;
}
