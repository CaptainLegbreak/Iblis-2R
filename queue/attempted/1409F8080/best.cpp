// cf2_glyphpath_computeOffset from the published source of FreeType 2.9.1 (src/psaux/pshints.c, src/base/ftcalc.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2007-2014 Adobe Systems Incorporated.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define CF2_Fixed  CF2_F16Dot16
#define SUB_INT32( a, b )                               \
          (FT_Int32)( (FT_UInt32)(a) - (FT_UInt32)(b) )
#define NEG_INT32( a )                                  \
          (FT_Int32)( (FT_UInt32)0 - (FT_UInt32)(a) )
#define ADD_INT32( a, b )                               \
          (FT_Int32)( (FT_UInt32)(a) + (FT_UInt32)(b) )
#define CF2_Int   FT_Fast
#define MUL_INT32( a, b )                               \
          (FT_Int32)( (FT_UInt32)(a) * (FT_UInt32)(b) )
#define cf2_doubleToFixed( f )                                           \
          ( (CF2_Fixed)( (f) * 65536.0 + 0.5 ) )

typedef signed int FT_Int32;
typedef unsigned int FT_UInt32;
typedef int FT_Fast;
typedef __int64 FT_Int64;
typedef unsigned char FT_Bool;
typedef signed long FT_Long;
typedef FT_Int32 CF2_F16Dot16;
typedef struct CF2_FontRec_ CF2_FontRec, *CF2_Font;
typedef struct CF2_OutlineCallbacksRec_ CF2_OutlineCallbacksRec, *CF2_OutlineCallbacks;
struct CF2_OutlineCallbacksRec_
{
  unsigned char  unk0x000[0x20]; /* 0x000 */
  FT_Fast windingMomentum;       /* 0x020 */
  unsigned char  unk0x024[0x14]; /* 0x024 */
};
typedef struct CF2_GlyphPathRec_
{
  CF2_Font font;                   /* 0x000 */
  CF2_OutlineCallbacks callbacks;  /* 0x008 */
  unsigned char  unk0x010[0x48CE]; /* 0x010 */
  FT_Bool darken;                  /* 0x48DE */
  unsigned char  unk0x48DF[0x29];  /* 0x48DF */
  CF2_F16Dot16 xOffset;            /* 0x4908 */
  CF2_F16Dot16 yOffset;            /* 0x490C */
  unsigned char  unk0x4910[0x58];  /* 0x4910 */
} CF2_GlyphPathRec, *CF2_GlyphPath;
struct CF2_FontRec_
{
  unsigned char  unk0x000[0x134]; /* 0x000 */
  FT_Bool reverseWinding;         /* 0x134 */
  unsigned char  unk0x135[0x15B]; /* 0x135 */
};

static __forceinline CF2_Int cf2_getWindingMomentum(CF2_Fixed x1, CF2_Fixed y1, CF2_Fixed x2, CF2_Fixed y2)
{
  /* cross product of pt1 position from origin with pt2 position from  */
  /* pt1; we reduce the precision so that the result fits into 32 bits */

  return ( x1 >> 16 ) * ( SUB_INT32( y2, y1 ) >> 16 ) -
         ( y1 >> 16 ) * ( SUB_INT32( x2, x1 ) >> 16 );
}

static __forceinline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{

  FT_Int64  ab = (FT_Int64)a_ * (FT_Int64)b_;

  /* this requires arithmetic right shift of signed numbers */
  return (FT_Long)( ( ab + 0x8000L - ( ab < 0 ) ) >> 16 );

}

// non-original: __restrict on `x` is not in FreeType's source. It stands for what whole-program linking knew: the
// image names this function's address nowhere but in these direct calls, and each passes the address of a local of
// the caller that is stored nowhere else.
//   0x1409F8397 in 0x1409F8310 (cf2_glyphpath_lineTo): x at [rsp+0x88], y at [rsp+0x80]
//   0x1409F8501 in 0x1409F84C0 (cf2_glyphpath_curveTo): x at [rsp+0xA8], y at [rsp+0xB0]
//   0x1409F8547 in 0x1409F84C0: x at [rsp+0xB8], y at [rsp+0xA0]
// 0x00000001409F8080
void sub_00000001409F8080(CF2_GlyphPath glyphpath, CF2_Fixed x1, CF2_Fixed y1, CF2_Fixed x2, CF2_Fixed y2, CF2_Fixed* __restrict x, CF2_Fixed* y)
{
  CF2_Fixed  dx = SUB_INT32( x2, x1 );
  CF2_Fixed  dy = SUB_INT32( y2, y1 );

  /* note: negative offsets don't work here; negate deltas to change */
  /* quadrants, below                                                */
  if ( glyphpath->font->reverseWinding )
  {
    dx = NEG_INT32( dx );
    dy = NEG_INT32( dy );
  }

  *x = *y = 0;

  if ( !glyphpath->darken )
      return;

  /* add momentum for this path element */
  glyphpath->callbacks->windingMomentum =
    ADD_INT32( glyphpath->callbacks->windingMomentum,
               cf2_getWindingMomentum( x1, y1, x2, y2 ) );

  /* note: allow mixed integer and fixed multiplication here */
  if ( dx >= 0 )
  {
    if ( dy >= 0 )
    {
      /* first quadrant, +x +y */

      if ( dx > MUL_INT32( 2, dy ) )
      {
        /* +x */
        *x = 0;
        *y = 0;
      }
      else if ( dy > MUL_INT32( 2, dx ) )
      {
        /* +y */
        *x = glyphpath->xOffset;
        *y = glyphpath->yOffset;
      }
      else
      {
        /* +x +y */
        *x = FT_MulFix( cf2_doubleToFixed( 0.7 ),
                        glyphpath->xOffset );
        *y = FT_MulFix( cf2_doubleToFixed( 1.0 - 0.7 ),
                        glyphpath->yOffset );
      }
    }
    else
    {
      /* fourth quadrant, +x -y */

      if ( dx > MUL_INT32( -2, dy ) )
      {
        /* +x */
        *x = 0;
        *y = 0;
      }
      else if ( NEG_INT32( dy ) > MUL_INT32( 2, dx ) )
      {
        /* -y */
        *x = NEG_INT32( glyphpath->xOffset );
        *y = glyphpath->yOffset;
      }
      else
      {
        /* +x -y */
        *x = FT_MulFix( cf2_doubleToFixed( -0.7 ),
                        glyphpath->xOffset );
        *y = FT_MulFix( cf2_doubleToFixed( 1.0 - 0.7 ),
                        glyphpath->yOffset );
      }
    }
  }
  else
  {
    if ( dy >= 0 )
    {
      /* second quadrant, -x +y */

      if ( NEG_INT32( dx ) > MUL_INT32( 2, dy ) )
      {
        /* -x */
        *x = 0;
        *y = MUL_INT32( 2, glyphpath->yOffset );
      }
      else if ( dy > MUL_INT32( -2, dx ) )
      {
        /* +y */
        *x = glyphpath->xOffset;
        *y = glyphpath->yOffset;
      }
      else
      {
        /* -x +y */
        *x = FT_MulFix( cf2_doubleToFixed( 0.7 ),
                        glyphpath->xOffset );
        *y = FT_MulFix( cf2_doubleToFixed( 1.0 + 0.7 ),
                        glyphpath->yOffset );
      }
    }
    else
    {
      /* third quadrant, -x -y */

      if ( NEG_INT32( dx ) > MUL_INT32( -2, dy ) )
      {
        /* -x */
        *x = 0;
        *y = MUL_INT32( 2, glyphpath->yOffset );
      }
      else if ( NEG_INT32( dy ) > MUL_INT32( -2, dx ) )
      {
        /* -y */
        *x = NEG_INT32( glyphpath->xOffset );
        *y = glyphpath->yOffset;
      }
      else
      {
        /* -x -y */
        *x = FT_MulFix( cf2_doubleToFixed( -0.7 ),
                        glyphpath->xOffset );
        *y = FT_MulFix( cf2_doubleToFixed( 1.0 + 0.7 ),
                        glyphpath->yOffset );
      }
    }
  }
}
