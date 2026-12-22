// cff_parse_font_matrix from the published source of FreeType 2.9.1 (src/cff/cffparse.c, src/base/ftcalc.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define TRUE   1
#define LONG_MIN (-2147483647L-1)
#define FT_LONG_MIN    LONG_MIN
#define LONG_MAX 2147483647L
#define FT_LONG_MAX    LONG_MAX
#define FT_ASSERT( condition )  do { } while ( 0 )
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
#define FT_TRACE( level, varformat )  do { } while ( 0 )
#define FT_TRACE4( varformat )  FT_TRACE( 4, varformat )
#define FT_TRACE1( varformat )  FT_TRACE( 1, varformat )

enum
{
  FT_Err_Ok = 0,
  FT_Err_Stack_Underflow = 0xa1
};

typedef unsigned __int64 FT_UInt64;
typedef signed long FT_Pos;
typedef struct FT_Vector_
{
  FT_Pos x; /* 0x000 */
  FT_Pos y; /* 0x004 */
} FT_Vector;
typedef unsigned char FT_Bool;
typedef unsigned char FT_Byte;
typedef signed short FT_Short;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef struct FT_Matrix_
{
  FT_Fixed xx, xy; /* 0x000 */
  FT_Fixed yx, yy; /* 0x008 */
} FT_Matrix;
typedef struct CFF_FontRecDictRec_
{
  unsigned char  unk0x000[0x30]; /* 0x000 */
  FT_Matrix font_matrix;         /* 0x030 */
  FT_Bool has_font_matrix;       /* 0x040 */
  unsigned char  unk0x041[0x3];  /* 0x041 */
  FT_ULong units_per_em;         /* 0x044 */
  FT_Vector font_offset;         /* 0x048 */
  unsigned char  unk0x050[0x6C]; /* 0x050 */
} CFF_FontRecDictRec, *CFF_FontRecDict;
typedef struct CFF_ParserRec_
{
  unsigned char  unk0x000[0x10]; /* 0x000 */
  FT_Byte* limit;                /* 0x010 */
  unsigned char  unk0x018[0x8];  /* 0x018 */
  FT_Byte** stack;               /* 0x020 */
  FT_Byte** top;                 /* 0x028 */
  unsigned char  unk0x030[0x8];  /* 0x030 */
  void* object;                  /* 0x038 */
  unsigned char  unk0x040[0x8];  /* 0x040 */
} CFF_ParserRec, *CFF_Parser;

static const FT_Long g_000000014165E108[10] = { 1L, 10L, 100L, 1000L, 10000L, 100000L, 1000000L, 10000000L, 100000000L, 1000000000L };   // 0x000000014165E108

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
  FT_TRACE4(( "!!!OVERFLOW:!!!" ));
  goto Exit;

Underflow:
  result = 0;
  FT_TRACE4(( "!!!UNDERFLOW:!!!" ));
  goto Exit;

Bad:
  result = 0;
  FT_TRACE4(( "!!!END OF DATA:!!!" ));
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
  FT_TRACE4(( "!!!END OF DATA:!!!" ));
  goto Exit;
}

static __forceinline FT_Fixed cff_parse_fixed_dynamic(CFF_Parser parser, FT_Byte** d, FT_Long* scaling)
{
  FT_ASSERT( scaling );

  if ( **d == 30 )
    return sub_00000001409DD4F0( *d, parser->limit, 0, scaling );
  else
  {
    FT_Long  number;
    FT_Int   integer_length;

    number = sub_00000001409DD440( d[0], d[1] );

    if ( number > 0x7FFFL )
    {
      for ( integer_length = 5; integer_length < 10; integer_length++ )
        if ( number < g_000000014165E108[integer_length] )
          break;

      if ( ( number / g_000000014165E108[integer_length - 5] ) > 0x7FFFL )
      {
        *scaling = integer_length - 4;
        return FT_DivFix( number, g_000000014165E108[integer_length - 4] );
      }
      else
      {
        *scaling = integer_length - 5;
        return FT_DivFix( number, g_000000014165E108[integer_length - 5] );
      }
    }
    else
    {
      *scaling = 0;
      return (FT_Long)( (FT_ULong)number << 16 );
    }
  }
}

// 0x00000001409DDA30
FT_Error sub_00000001409DDA30(CFF_Parser parser)
{
  CFF_FontRecDict  dict   = (CFF_FontRecDict)parser->object;
  FT_Matrix*       matrix = &dict->font_matrix;
  FT_Vector*       offset = &dict->font_offset;
  FT_ULong*        upm    = &dict->units_per_em;
  FT_Byte**        data   = parser->stack;
  FT_Error         error  = FT_Err_Stack_Underflow;

  if ( parser->top >= parser->stack + 6 )
  {
    FT_Fixed  values[6];
    FT_Long   scalings[6];

    FT_Long  min_scaling, max_scaling;
    int      i;

    error = FT_Err_Ok;

    dict->has_font_matrix = TRUE;

    /* We expect a well-formed font matrix, this is, the matrix elements */
    /* `xx' and `yy' are of approximately the same magnitude.  To avoid  */
    /* loss of precision, we use the magnitude of the largest matrix     */
    /* element to scale all other elements.  The scaling factor is then  */
    /* contained in the `units_per_em' value.                            */

    max_scaling = FT_LONG_MIN;
    min_scaling = FT_LONG_MAX;

    for ( i = 0; i < 6; i++ )
    {
      values[i] = cff_parse_fixed_dynamic( parser, data++, &scalings[i] );
      if ( values[i] )
      {
        if ( scalings[i] > max_scaling )
          max_scaling = scalings[i];
        if ( scalings[i] < min_scaling )
          min_scaling = scalings[i];
      }
    }

    if ( max_scaling < -9                  ||
         max_scaling > 0                   ||
         ( max_scaling - min_scaling ) < 0 ||
         ( max_scaling - min_scaling ) > 9 )
    {
      /* Return default matrix in case of unlikely values. */

      FT_TRACE1(( "sub_00000001409DDA30:"
                  " strange scaling values (minimum %d, maximum %d),\n"
                  "                      "
                  " using default matrix\n", min_scaling, max_scaling ));

      matrix->xx = 0x10000L;
      matrix->yx = 0;
      matrix->xy = 0;
      matrix->yy = 0x10000L;
      offset->x  = 0;
      offset->y  = 0;
      *upm       = 1;

      goto Exit;
    }

    for ( i = 0; i < 6; i++ )
    {
      FT_Fixed  value = values[i];
      FT_Long   divisor, half_divisor;

      if ( !value )
        continue;

      divisor      = g_000000014165E108[max_scaling - scalings[i]];
      half_divisor = divisor >> 1;

      if ( value < 0 )
      {
        if ( FT_LONG_MIN + half_divisor < value )
          values[i] = ( value - half_divisor ) / divisor;
        else
          values[i] = FT_LONG_MIN / divisor;
      }
      else
      {
        if ( FT_LONG_MAX - half_divisor > value )
          values[i] = ( value + half_divisor ) / divisor;
        else
          values[i] = FT_LONG_MAX / divisor;
      }
    }

    matrix->xx = values[0];
    matrix->yx = values[1];
    matrix->xy = values[2];
    matrix->yy = values[3];
    offset->x  = values[4];
    offset->y  = values[5];

    *upm = (FT_ULong)g_000000014165E108[-max_scaling];

    FT_TRACE4(( " [%f %f %f %f %f %f]\n",
                (double)matrix->xx / *upm / 65536,
                (double)matrix->xy / *upm / 65536,
                (double)matrix->yx / *upm / 65536,
                (double)matrix->yy / *upm / 65536,
                (double)offset->x  / *upm / 65536,
                (double)offset->y  / *upm / 65536 ));
  }

Exit:
  return error;
}
