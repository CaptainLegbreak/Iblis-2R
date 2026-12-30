// cf2_computeDarkening from the published source of FreeType 2.9.1 (src/psaux/psfont.c, src/base/ftcalc.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2007-2014 Adobe Systems Incorporated.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define CF2_Fixed  CF2_F16Dot16
#define cf2_doubleToFixed( f )                                           \
          ( (CF2_Fixed)( (f) * 65536.0 + 0.5 ) )
#define cf2_intToFixed( i )                                              \
          ( (CF2_Fixed)( (FT_UInt32)(i) << 16 ) )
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

typedef signed int FT_Int32;
typedef unsigned int FT_UInt32;
typedef __int64 FT_Int64;
typedef unsigned __int64 FT_UInt64;
typedef unsigned char FT_Bool;
typedef signed int FT_Int;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef FT_Int32 CF2_F16Dot16;

static __forceinline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{

  FT_Int64  ab = (FT_Int64)a_ * (FT_Int64)b_;

  /* this requires arithmetic right shift of signed numbers */
  return (FT_Long)( ( ab + 0x8000L - ( ab < 0 ) ) >> 16 );

}

static __forceinline FT_Int FT_MSB(FT_UInt32 z)
{
  FT_Int  shift = 0;

  /* determine msb bit index in `shift' */
  if ( z & 0xFFFF0000UL )
  {
    z     >>= 16;
    shift  += 16;
  }
  if ( z & 0x0000FF00UL )
  {
    z     >>= 8;
    shift  += 8;
  }
  if ( z & 0x000000F0UL )
  {
    z     >>= 4;
    shift  += 4;
  }
  if ( z & 0x0000000CUL )
  {
    z     >>= 2;
    shift  += 2;
  }
  if ( z & 0x00000002UL )
  {
 /* z     >>= 1; */
    shift  += 1;
  }

  return shift;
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

// 0x0000000140982C90
void sub_0000000140982C90(CF2_Fixed emRatio, CF2_Fixed ppem, CF2_Fixed stemWidth, CF2_Fixed* darkenAmount, CF2_Fixed boldenAmount, FT_Bool stemDarkened, FT_Int* darkenParams)
{
  /*
   * Total darkening amount is computed in 1000 unit character space
   * using the modified 5 part curve as Adobe's Avalon rasterizer.
   * The darkening amount is smaller for thicker stems.
   * It becomes zero when the stem is thicker than 2.333 pixels.
   *
   * By default, we use
   *
   *   darkenAmount = 0.4 pixels   if scaledStem <= 0.5 pixels,
   *   darkenAmount = 0.275 pixels if 1 <= scaledStem <= 1.667 pixels,
   *   darkenAmount = 0 pixel      if scaledStem >= 2.333 pixels,
   *
   * and piecewise linear in-between:
   *
   *
   *   darkening
   *       ^
   *       |
   *       |      (x1,y1)
   *       |--------+
   *       |         \
   *       |          \
   *       |           \          (x3,y3)
   *       |            +----------+
   *       |        (x2,y2)         \
   *       |                         \
   *       |                          \
   *       |                           +-----------------
   *       |                         (x4,y4)
   *       +--------------------------------------------->   stem
   *                                                       thickness
   *
   *
   * This corresponds to the following values for the
   * `darkening-parameters' property:
   *
   *   (x1, y1) = (500, 400)
   *   (x2, y2) = (1000, 275)
   *   (x3, y3) = (1667, 275)
   *   (x4, y4) = (2333, 0)
   *
   */

  /* Internal calculations are done in units per thousand for */
  /* convenience. The x axis is scaled stem width in          */
  /* thousandths of a pixel. That is, 1000 is 1 pixel.        */
  /* The y axis is darkening amount in thousandths of a pixel.*/
  /* In the code, below, dividing by ppem and                 */
  /* adjusting for emRatio converts darkenAmount to character */
  /* space (font units).                                      */
  CF2_Fixed  stemWidthPer1000, scaledStem;
  FT_Int     logBase2;

  *darkenAmount = 0;

  if ( boldenAmount == 0 && !stemDarkened )
    return;

  /* protect against range problems and divide by zero */
  if ( emRatio < cf2_doubleToFixed( .01 ) )
    return;

  if ( stemDarkened )
  {
    FT_Int  x1 = darkenParams[0];
    FT_Int  y1 = darkenParams[1];
    FT_Int  x2 = darkenParams[2];
    FT_Int  y2 = darkenParams[3];
    FT_Int  x3 = darkenParams[4];
    FT_Int  y3 = darkenParams[5];
    FT_Int  x4 = darkenParams[6];
    FT_Int  y4 = darkenParams[7];

    /* convert from true character space to 1000 unit character space; */
    /* add synthetic emboldening effect                                */

    /* `stemWidthPer1000' will not overflow for a legitimate font      */

    stemWidthPer1000 = FT_MulFix( stemWidth + boldenAmount, emRatio );

    /* `scaledStem' can easily overflow, so we must clamp its maximum  */
    /* value; the test doesn't need to be precise, but must be         */
    /* conservative.  The clamp value (default 2333) where             */
    /* `darkenAmount' is zero is well below the overflow value of      */
    /* 32767.                                                          */
    /*                                                                 */
    /* FT_MSB computes the integer part of the base 2 logarithm.  The  */
    /* number of bits for the product is 1 or 2 more than the sum of   */
    /* logarithms; remembering that the 16 lowest bits of the fraction */
    /* are dropped this is correct to within a factor of almost 4.     */
    /* For example, 0x80.0000 * 0x80.0000 = 0x4000.0000 is 23+23 and   */
    /* is flagged as possible overflow because 0xFF.FFFF * 0xFF.FFFF = */
    /* 0xFFFF.FE00 is also 23+23.                                      */

    logBase2 = FT_MSB( (FT_UInt32)stemWidthPer1000 ) +
                 FT_MSB( (FT_UInt32)ppem );

    if ( logBase2 >= 46 )
      /* possible overflow */
      scaledStem = cf2_intToFixed( x4 );
    else
      scaledStem = FT_MulFix( stemWidthPer1000, ppem );

    /* now apply the darkening parameters */

    if ( scaledStem < cf2_intToFixed( x1 ) )
      *darkenAmount = FT_DivFix( cf2_intToFixed( y1 ), ppem );

    else if ( scaledStem < cf2_intToFixed( x2 ) )
    {
      FT_Int  xdelta = x2 - x1;
      FT_Int  ydelta = y2 - y1;
      FT_Int  x      = stemWidthPer1000 -
                         FT_DivFix( cf2_intToFixed( x1 ), ppem );

      if ( !xdelta )
        goto Try_x3;

      *darkenAmount = sub_0000000140962BD0( x, ydelta, xdelta ) +
                        FT_DivFix( cf2_intToFixed( y1 ), ppem );
    }

    else if ( scaledStem < cf2_intToFixed( x3 ) )
    {
    Try_x3:
      {
        FT_Int  xdelta = x3 - x2;
        FT_Int  ydelta = y3 - y2;
        FT_Int  x      = stemWidthPer1000 -
                           FT_DivFix( cf2_intToFixed( x2 ), ppem );

        if ( !xdelta )
          goto Try_x4;

        *darkenAmount = sub_0000000140962BD0( x, ydelta, xdelta ) +
                          FT_DivFix( cf2_intToFixed( y2 ), ppem );
      }
    }

    else if ( scaledStem < cf2_intToFixed( x4 ) )
    {
    Try_x4:
      {
        FT_Int  xdelta = x4 - x3;
        FT_Int  ydelta = y4 - y3;
        FT_Int  x      = stemWidthPer1000 -
                           FT_DivFix( cf2_intToFixed( x3 ), ppem );

        if ( !xdelta )
          goto Use_y4;

        *darkenAmount = sub_0000000140962BD0( x, ydelta, xdelta ) +
                          FT_DivFix( cf2_intToFixed( y3 ), ppem );
      }
    }

    else
    {
    Use_y4:
      *darkenAmount = FT_DivFix( cf2_intToFixed( y4 ), ppem );
    }

    /* use half the amount on each side and convert back to true */
    /* character space                                           */
    *darkenAmount = FT_DivFix( *darkenAmount, 2 * emRatio );
  }

  /* add synthetic emboldening effect in character space */
  *darkenAmount += boldenAmount / 2;
}
