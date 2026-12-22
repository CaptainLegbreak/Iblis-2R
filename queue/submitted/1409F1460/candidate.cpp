// PS_Conv_ToFixed from the published source of FreeType 2.9.1 (src/psaux/psconv.c, src/base/ftcalc.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2006-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define FT_BOOL( x )  ( (FT_Bool)( x ) )
#define IS_PS_NEWLINE( ch ) \
  ( (ch) == '\r' ||         \
    (ch) == '\n' )
#define IS_PS_SPACE( ch )  \
  ( (ch) == ' '         || \
    IS_PS_NEWLINE( ch ) || \
    (ch) == '\t'        || \
    (ch) == '\f'        || \
    (ch) == '\0' )
#define OP  >=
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
#define FT_TRACE( level, varformat )  do { } while ( 0 )
#define FT_TRACE4( varformat )  FT_TRACE( 4, varformat )

typedef unsigned int FT_UInt32;
typedef unsigned __int64 FT_UInt64;
typedef unsigned char FT_Bool;
typedef signed char FT_Char;
typedef unsigned char FT_Byte;
typedef signed int FT_Int;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_Fixed;

// PS_Conv_Strtol
FT_Long sub_00000001409F12B0(FT_Byte** cursor, FT_Byte* limit, FT_Long base);   // 0x00000001409F12B0
// iblis: differs FreeType 2.9 declares it with these types; the ABI is the same
extern const FT_Char g_0000000141660160[128];   // 0x0000000141660160

static __forceinline FT_Long PS_Conv_ToInt(FT_Byte** cursor, FT_Byte* limit)
{
  FT_Byte*  p = *cursor;
  FT_Byte*  curp;

  FT_Long   num;

  curp = p;
  num  = sub_00000001409F12B0( &p, limit, 10 );

  if ( p == curp )
    return 0;

  if ( p < limit && *p == '#' )
  {
    p++;

    curp = p;
    num  = sub_00000001409F12B0( &p, limit, num );

    if ( p == curp )
      return 0;
  }

  *cursor = p;

  return num;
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

// 0x00000001409F1460
FT_Fixed sub_00000001409F1460(FT_Byte** cursor, FT_Byte* limit, FT_Long power_ten)
{
  FT_Byte*  p = *cursor;
  FT_Byte*  curp;

  FT_Fixed  integral = 0;
  FT_Long   decimal  = 0;
  FT_Long   divider  = 1;

  FT_Bool   sign           = 0;
  FT_Bool   have_overflow  = 0;
  FT_Bool   have_underflow = 0;

  if ( p >= limit )
    goto Bad;

  if ( *p == '-' || *p == '+' )
  {
    sign = FT_BOOL( *p == '-' );

    p++;
    if ( p == limit )
      goto Bad;

    /* only a single sign is allowed */
    if ( *p == '-' || *p == '+' )
      return 0;
  }

  /* read the integer part */
  if ( *p != '.' )
  {
    curp     = p;
    integral = PS_Conv_ToInt( &p, limit );

    if ( p == curp )
      return 0;

    if ( integral > 0x7FFF )
      have_overflow = 1;
    else
      integral = (FT_Fixed)( (FT_UInt32)integral << 16 );
  }

  /* read the decimal part */
  if ( p < limit && *p == '.' )
  {
    p++;

    for ( ; p < limit; p++ )
    {
      FT_Char  c;

      if ( IS_PS_SPACE( *p ) || *p OP 0x80 )
        break;

      c = g_0000000141660160[*p & 0x7F];

      if ( c < 0 || c >= 10 )
        break;

      /* only add digit if we don't overflow */
      if ( divider < 0xCCCCCCCL && decimal < 0xCCCCCCCL )
      {
        decimal = decimal * 10 + c;

        if ( !integral && power_ten > 0 )
          power_ten--;
        else
          divider *= 10;
      }
    }
  }

  /* read exponent, if any */
  if ( p + 1 < limit && ( *p == 'e' || *p == 'E' ) )
  {
    FT_Long  exponent;

    p++;

    curp     = p;
    exponent = PS_Conv_ToInt( &p, limit );

    if ( curp == p )
      return 0;

    /* arbitrarily limit exponent */
    if ( exponent > 1000 )
      have_overflow = 1;
    else if ( exponent < -1000 )
      have_underflow = 1;
    else
      power_ten += exponent;
  }

  *cursor = p;

  if ( !integral && !decimal )
    return 0;

  if ( have_overflow )
    goto Overflow;
  if ( have_underflow )
    goto Underflow;

  while ( power_ten > 0 )
  {
    if ( integral >= 0xCCCCCCCL )
      goto Overflow;
    integral *= 10;

    if ( decimal >= 0xCCCCCCCL )
    {
      if ( divider == 1 )
        goto Overflow;
      divider /= 10;
    }
    else
      decimal *= 10;

    power_ten--;
  }

  while ( power_ten < 0 )
  {
    integral /= 10;
    if ( divider < 0xCCCCCCCL )
      divider *= 10;
    else
      decimal /= 10;

    if ( !integral && !decimal )
      goto Underflow;

    power_ten++;
  }

  if ( decimal )
  {
    decimal = FT_DivFix( decimal, divider );
    /* it's not necessary to check this addition for overflow */
    /* due to the structure of the real number representation */
    integral += decimal;
  }

Exit:
  if ( sign )
    integral = -integral;

  return integral;

Bad:
  FT_TRACE4(( "!!!END OF DATA:!!!" ));
  return 0;

Overflow:
  integral = 0x7FFFFFFFL;
  FT_TRACE4(( "!!!OVERFLOW:!!!" ));
  goto Exit;

Underflow:
  FT_TRACE4(( "!!!UNDERFLOW:!!!" ));
  return 0;
}
