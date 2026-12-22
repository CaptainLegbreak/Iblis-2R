// cff_blend_doBlend from the published source of FreeType 2.9.1 (src/cff/cffload.c, src/base/ftutil.c, src/base/ftcalc.c, src/cff/cffparse.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

template <typename T>
inline T* cplusplus_typeof( T*, void* v ) { return static_cast<T*>( v ); }

#define FT_MEM_SET_ERROR( cond )  ( (cond), error != 0 )
#define FT_ASSIGNP( p, val )  (p) = cplusplus_typeof( (p), (val) )
#define FT_ASSIGNP_INNER( p, exp )  FT_ASSIGNP( p, exp )
#define NULL  0
#define INT_MAX 2147483647
#define FT_INT_MAX    INT_MAX
#define ft_memset   memset
#define FT_MEM_SET( dest, byte, count )               \
          ft_memset( dest, byte, (FT_Offset)(count) )
#define FT_MEM_ZERO( dest, count )  FT_MEM_SET( dest, 0, count )
#define FT_MEM_REALLOC( ptr, cursz, newsz )                        \
          FT_ASSIGNP_INNER( ptr, ft_mem_realloc( memory,           \
                                                 1,                \
                                                 (FT_Long)(cursz), \
                                                 (FT_Long)(newsz), \
                                                 (ptr),            \
                                                 &error ) )
#define FT_REALLOC( ptr, cursz, newsz )                           \
          FT_MEM_SET_ERROR( FT_MEM_REALLOC( ptr, cursz, newsz ) )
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
#define FT_MIN( a, b )  ( (a) < (b) ? (a) : (b) )

enum
{
  FT_Err_Ok = 0,
  FT_Err_Array_Too_Large = 0xa,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Out_Of_Memory = 0x40,
  FT_Err_Stack_Underflow = 0xa1
};

typedef unsigned __int64 size_t;
typedef __int64 ptrdiff_t;
typedef signed int FT_Int32;
typedef unsigned int FT_UInt32;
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
typedef ptrdiff_t FT_PtrDist;
typedef struct CFF_FontRec_* CFF_Font;
typedef struct CFF_BlendRec_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  CFF_Font font;                 /* 0x008 */
  unsigned char  unk0x010[0x10]; /* 0x010 */
  FT_UInt lenBV;                 /* 0x020 */
  unsigned char  unk0x024[0x4];  /* 0x024 */
  FT_Int32* BV;                  /* 0x028 */
} CFF_BlendRec, *CFF_Blend;
typedef struct CFF_SubFontRec_* CFF_SubFont;
typedef struct CFF_SubFontRec_
{
  unsigned char  unk0x000[0x238]; /* 0x000 */
  CFF_BlendRec blend;             /* 0x238 */
  unsigned char  unk0x268[0x10];  /* 0x268 */
  FT_Byte* blend_stack;           /* 0x278 */
  FT_Byte* blend_top;             /* 0x280 */
  FT_UInt blend_used;             /* 0x288 */
  FT_UInt blend_alloc;            /* 0x28C */
  unsigned char  unk0x290[0x40];  /* 0x290 */
} CFF_SubFontRec;
typedef struct CFF_FontRec_
{
  unsigned char  unk0x000[0x10];   /* 0x000 */
  FT_Memory memory;                /* 0x010 */
  unsigned char  unk0x018[0x1128]; /* 0x018 */
} CFF_FontRec;
typedef struct CFF_ParserRec_
{
  unsigned char  unk0x000[0x10]; /* 0x000 */
  FT_Byte* limit;                /* 0x010 */
  unsigned char  unk0x018[0x8];  /* 0x018 */
  FT_Byte** stack;               /* 0x020 */
  FT_Byte** top;                 /* 0x028 */
  unsigned char  unk0x030[0x18]; /* 0x030 */
} CFF_ParserRec, *CFF_Parser;

// memset
void* memset(void*, int, size_t);   // 0x0000000141571240
extern const FT_Long g_000000014165E108[];   // 0x000000014165E108
// iblis: differs FreeType 2.9 declares it with these types; the ABI is the same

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

// cff_parse_real
// 0x00000001409DD4F0
static __declspec(noinline) FT_Fixed sub_00000001409DD4F0(FT_Byte* start, FT_Byte* limit, FT_Long power_ten, FT_Long* scaling)
{
  FT_Byte*  p = start;
  FT_Int    nib;
  FT_UInt   phase;

  FT_Long   result, number, exponent;
  FT_Int    sign = 0, exponent_sign = 0, have_overflow = 0;
  FT_Long   exponent_add, integer_length, fraction_length;

  if ( scaling )
    *scaling = 0;

  result = 0;

  number   = 0;
  exponent = 0;

  exponent_add    = 0;
  integer_length  = 0;
  fraction_length = 0;

  /* First of all, read the integer part. */
  phase = 4;

  for (;;)
  {
    /* If we entered this iteration with phase == 4, we need to */
    /* read a new byte.  This also skips past the initial 0x1E. */
    if ( phase )
    {
      p++;

      /* Make sure we don't read past the end. */
      if ( p >= limit )
        goto Bad;
    }

    /* Get the nibble. */
    nib   = (FT_Int)( p[0] >> phase ) & 0xF;
    phase = 4 - phase;

    if ( nib == 0xE )
      sign = 1;
    else if ( nib > 9 )
      break;
    else
    {
      /* Increase exponent if we can't add the digit. */
      if ( number >= 0xCCCCCCCL )
        exponent_add++;
      /* Skip leading zeros. */
      else if ( nib || number )
      {
        integer_length++;
        number = number * 10 + nib;
      }
    }
  }

  /* Read fraction part, if any. */
  if ( nib == 0xA )
    for (;;)
    {
      /* If we entered this iteration with phase == 4, we need */
      /* to read a new byte.                                   */
      if ( phase )
      {
        p++;

        /* Make sure we don't read past the end. */
        if ( p >= limit )
          goto Bad;
      }

      /* Get the nibble. */
      nib   = ( p[0] >> phase ) & 0xF;
      phase = 4 - phase;
      if ( nib >= 10 )
        break;

      /* Skip leading zeros if possible. */
      if ( !nib && !number )
        exponent_add--;
      /* Only add digit if we don't overflow. */
      else if ( number < 0xCCCCCCCL && fraction_length < 9 )
      {
        fraction_length++;
        number = number * 10 + nib;
      }
    }

  /* Read exponent, if any. */
  if ( nib == 12 )
  {
    exponent_sign = 1;
    nib           = 11;
  }

  if ( nib == 11 )
  {
    for (;;)
    {
      /* If we entered this iteration with phase == 4, */
      /* we need to read a new byte.                   */
      if ( phase )
      {
        p++;

        /* Make sure we don't read past the end. */
        if ( p >= limit )
          goto Bad;
      }

      /* Get the nibble. */
      nib   = ( p[0] >> phase ) & 0xF;
      phase = 4 - phase;
      if ( nib >= 10 )
        break;

      /* Arbitrarily limit exponent. */
      if ( exponent > 1000 )
        have_overflow = 1;
      else
        exponent = exponent * 10 + nib;
    }

    if ( exponent_sign )
      exponent = -exponent;
  }

  if ( !number )
    goto Exit;

  if ( have_overflow )
  {
    if ( exponent_sign )
      goto Underflow;
    else
      goto Overflow;
  }

  /* We don't check `power_ten' and `exponent_add'. */
  exponent += power_ten + exponent_add;

  if ( scaling )
  {
    /* Only use `fraction_length'. */
    fraction_length += integer_length;
    exponent        += integer_length;

    if ( fraction_length <= 5 )
    {
      if ( number > 0x7FFFL )
      {
        result   = FT_DivFix( number, 10 );
        *scaling = exponent - fraction_length + 1;
      }
      else
      {
        if ( exponent > 0 )
        {
          FT_Long  new_fraction_length, shift;

          /* Make `scaling' as small as possible. */
          new_fraction_length = FT_MIN( exponent, 5 );
          shift               = new_fraction_length - fraction_length;

          if ( shift > 0 )
          {
            exponent -= new_fraction_length;
            number   *= g_000000014165E108[shift];
            if ( number > 0x7FFFL )
            {
              number   /= 10;
              exponent += 1;
            }
          }
          else
            exponent -= fraction_length;
        }
        else
          exponent -= fraction_length;

        result   = (FT_Long)( (FT_ULong)number << 16 );
        *scaling = exponent;
      }
    }
    else
    {
      if ( ( number / g_000000014165E108[fraction_length - 5] ) > 0x7FFFL )
      {
        result   = FT_DivFix( number, g_000000014165E108[fraction_length - 4] );
        *scaling = exponent - 4;
      }
      else
      {
        result   = FT_DivFix( number, g_000000014165E108[fraction_length - 5] );
        *scaling = exponent - 5;
      }
    }
  }
  else
  {
    integer_length  += exponent;
    fraction_length -= exponent;

    if ( integer_length > 5 )
      goto Overflow;
    if ( integer_length < -5 )
      goto Underflow;

    /* Remove non-significant digits. */
    if ( integer_length < 0 )
    {
      number          /= g_000000014165E108[-integer_length];
      fraction_length += integer_length;
    }

    /* this can only happen if exponent was non-zero */
    if ( fraction_length == 10 )
    {
      number          /= 10;
      fraction_length -= 1;
    }

    /* Convert into 16.16 format. */
    if ( fraction_length > 0 )
    {
      if ( ( number / g_000000014165E108[fraction_length] ) > 0x7FFFL )
        goto Exit;

      result = FT_DivFix( number, g_000000014165E108[fraction_length] );
    }
    else
    {
      number *= g_000000014165E108[-fraction_length];

      if ( number > 0x7FFFL )
        goto Overflow;

      result = (FT_Long)( (FT_ULong)number << 16 );
    }
  }

Exit:
  if ( sign )
    result = -result;

  return result;

Overflow:
  result = 0x7FFFFFFFL;
  goto Exit;

Underflow:
  result = 0;
  goto Exit;

Bad:
  result = 0;
  goto Exit;
}

// cff_parse_integer
// 0x00000001409DD440
static __declspec(noinline) FT_Long sub_00000001409DD440(FT_Byte* start, FT_Byte* limit)
{
  FT_Byte*  p   = start;
  FT_Int    v   = *p++;
  FT_Long   val = 0;

  if ( v == 28 )
  {
    if ( p + 2 > limit )
      goto Bad;

    val = (FT_Short)( ( (FT_UShort)p[0] << 8 ) | p[1] );
  }
  else if ( v == 29 )
  {
    if ( p + 4 > limit )
      goto Bad;

    val = (FT_Long)( ( (FT_ULong)p[0] << 24 ) |
                     ( (FT_ULong)p[1] << 16 ) |
                     ( (FT_ULong)p[2] <<  8 ) |
                       (FT_ULong)p[3]         );
  }
  else if ( v < 247 )
  {
    val = v - 139;
  }
  else if ( v < 251 )
  {
    if ( p + 1 > limit )
      goto Bad;

    val = ( v - 247 ) * 256 + p[0] + 108;
  }
  else
  {
    if ( p + 1 > limit )
      goto Bad;

    val = -( v - 251 ) * 256 - p[0] - 108;
  }

Exit:
  return val;

Bad:
  val = 0;
  goto Exit;
}

static __forceinline FT_Long cff_parse_num(CFF_Parser parser, FT_Byte** d)
{
  if ( **d == 30 )
  {
    /* binary-coded decimal is truncated to integer */
    return sub_00000001409DD4F0( *d, parser->limit, 0, NULL ) >> 16;
  }

  else if ( **d == 255 )
  {
    /* 16.16 fixed point is used internally for CFF2 blend results. */
    /* Since these are trusted values, a limit check is not needed. */

    /* After the 255, 4 bytes give the number.                 */
    /* The blend value is converted to integer, with rounding; */
    /* due to the right-shift we don't need the lowest byte.   */
    return (FT_Short)(
             ( ( ( (FT_UInt32)*( d[0] + 1 ) << 16 ) |
                 ( (FT_UInt32)*( d[0] + 2 ) <<  8 ) |
                   (FT_UInt32)*( d[0] + 3 )         ) + 0x80U ) >> 8 );
  }

  else
    return sub_00000001409DD440( *d, parser->limit );
}

// 0x00000001409E08D0
FT_Error sub_00000001409E08D0(CFF_SubFont subFont, CFF_Parser parser, FT_UInt numBlends)
{
  FT_UInt  delta;
  FT_UInt  base;
  FT_UInt  i, j;
  FT_UInt  size;

  CFF_Blend  blend = &subFont->blend;

  FT_Memory  memory = subFont->blend.font->memory; /* for FT_REALLOC */
  FT_Error   error  = FT_Err_Ok;                   /* for FT_REALLOC */

  /* compute expected number of operands for this blend */
  FT_UInt  numOperands = (FT_UInt)( numBlends * blend->lenBV );
  FT_UInt  count       = (FT_UInt)( parser->top - 1 - parser->stack );

  if ( numOperands > count )
  {

    error = FT_Err_Stack_Underflow;
    goto Exit;
  }

  /* check whether we have room for `numBlends' values at `blend_top' */
  size = 5 * numBlends;           /* add 5 bytes per entry    */
  if ( subFont->blend_used + size > subFont->blend_alloc )
  {
    FT_Byte*  blend_stack_old = subFont->blend_stack;
    FT_Byte*  blend_top_old   = subFont->blend_top;

    /* increase or allocate `blend_stack' and reset `blend_top'; */
    /* prepare to append `numBlends' values to the buffer        */
    if ( FT_REALLOC( subFont->blend_stack,
                     subFont->blend_alloc,
                     subFont->blend_alloc + size ) )
      goto Exit;

    subFont->blend_top    = subFont->blend_stack + subFont->blend_used;
    subFont->blend_alloc += size;

    /* iterate over the parser stack and adjust pointers */
    /* if the reallocated buffer has a different address */
    if ( blend_stack_old                         &&
         subFont->blend_stack != blend_stack_old )
    {
      FT_PtrDist  offset = subFont->blend_stack - blend_stack_old;
      FT_Byte**   p;

      for ( p = parser->stack; p < parser->top; p++ )
      {
        if ( *p >= blend_stack_old && *p < blend_top_old )
          *p += offset;
      }
    }
  }
  subFont->blend_used += size;

  base  = count - numOperands;     /* index of first blend arg */
  delta = base + numBlends;        /* index of first delta arg */

  for ( i = 0; i < numBlends; i++ )
  {
    const FT_Int32*  weight = &blend->BV[1];
    FT_UInt32        sum;

    /* convert inputs to 16.16 fixed point */
    sum = cff_parse_num( parser, &parser->stack[i + base] ) * 0x10000;

    for ( j = 1; j < blend->lenBV; j++ )
      sum += cff_parse_num( parser, &parser->stack[delta++] ) * *weight++;

    /* point parser stack to new value on blend_stack */
    parser->stack[i + base] = subFont->blend_top;

    /* Push blended result as Type 2 5-byte fixed point number.  This */
    /* will not conflict with actual DICTs because 255 is a reserved  */
    /* opcode in both CFF and CFF2 DICTs.  See `cff_parse_num' for    */
    /* decode of this, which rounds to an integer.                    */
    *subFont->blend_top++ = 255;
    *subFont->blend_top++ = (FT_Byte)( sum >> 24 );
    *subFont->blend_top++ = (FT_Byte)( sum >> 16 );
    *subFont->blend_top++ = (FT_Byte)( sum >>  8 );
    *subFont->blend_top++ = (FT_Byte)sum;
  }

  /* leave only numBlends results on parser stack */
  parser->top = &parser->stack[base + numBlends];

Exit:
  return error;
}
