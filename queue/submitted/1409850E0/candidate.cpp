// cf2_glyphpath_pushPrevElem from the published source of FreeType 2.9.1 (src/psaux/pshints.c, src/base/ftcalc.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2007-2014 Adobe Systems Incorporated.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define FALSE  0
#define FT_ASSERT( condition )  do { } while ( 0 )
#define cf2_perp( a, b )                                    \
          ( FT_MulFix( a.x, b.y ) - FT_MulFix( a.y, b.x ) )
#define CF2_CS_SCALE( x )         \
          ( ( (x) + 0x10 ) >> 5 )
#define CF2_Fixed  CF2_F16Dot16
#define SUB_INT32( a, b )                               \
          (FT_Int32)( (FT_UInt32)(a) - (FT_UInt32)(b) )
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
#define ADD_INT32( a, b )                               \
          (FT_Int32)( (FT_UInt32)(a) + (FT_UInt32)(b) )
#define NEG_INT32( a )                                  \
          (FT_Int32)( (FT_UInt32)0 - (FT_UInt32)(a) )
#define cf2_fixedAbs( x )                                                \
          ( (x) < 0 ? NEG_INT32( x ) : (x) )
#define TRUE   1
#define CF2_UInt  FT_UFast

enum
{
  CF2_PathOpLineTo = 2,
  CF2_PathOpCubeTo = 4,
  CF2_MAX_HINT_EDGES = 0xc0
};

typedef signed int FT_Int32;
typedef unsigned int FT_UInt32;
typedef int FT_Fast;
typedef unsigned int FT_UFast;
typedef __int64 FT_Int64;
typedef unsigned __int64 FT_UInt64;
typedef signed long FT_Pos;
typedef struct FT_Vector_
{
  FT_Pos x; /* 0x000 */
  FT_Pos y; /* 0x004 */
} FT_Vector;
typedef unsigned char FT_Bool;
typedef signed int FT_Int;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef FT_Int32 CF2_F16Dot16;
typedef struct CF2_Matrix_
{
  CF2_F16Dot16 a;               /* 0x000 */
  CF2_F16Dot16 b;               /* 0x004 */
  CF2_F16Dot16 c;               /* 0x008 */
  CF2_F16Dot16 d;               /* 0x00C */
  unsigned char  unk0x010[0x8]; /* 0x010 */
} CF2_Matrix;
typedef struct CF2_FontRec_ CF2_FontRec, *CF2_Font;
typedef struct CF2_HintRec_ CF2_HintRec, *CF2_Hint;
typedef struct CF2_CallbackParamsRec_
{
  FT_Vector pt0; /* 0x000 */
  FT_Vector pt1; /* 0x008 */
  FT_Vector pt2; /* 0x010 */
  FT_Vector pt3; /* 0x018 */
  FT_Fast op;    /* 0x020 */
} CF2_CallbackParamsRec, *CF2_CallbackParams;
typedef struct CF2_OutlineCallbacksRec_ CF2_OutlineCallbacksRec, *CF2_OutlineCallbacks;
typedef void (*CF2_Callback_Type)( CF2_OutlineCallbacks callbacks, const CF2_CallbackParams params );
struct CF2_OutlineCallbacksRec_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  CF2_Callback_Type lineTo;      /* 0x008 */
  unsigned char  unk0x010[0x8];  /* 0x010 */
  CF2_Callback_Type cubeTo;      /* 0x018 */
  unsigned char  unk0x020[0x18]; /* 0x020 */
};
struct CF2_HintRec_
{
  unsigned char  unk0x000[0x10]; /* 0x000 */
  CF2_F16Dot16 csCoord;          /* 0x010 */
  CF2_F16Dot16 dsCoord;          /* 0x014 */
  CF2_F16Dot16 scale;            /* 0x018 */
  unsigned char  unk0x01C[0x4];  /* 0x01C */
};
typedef struct CF2_HintMapRec_
{
  CF2_Font font;                        /* 0x000 */
  unsigned char  unk0x008[0x11];        /* 0x008 */
  FT_Bool hinted;                       /* 0x019 */
  unsigned char  unk0x01A[0x2];         /* 0x01A */
  CF2_F16Dot16 scale;                   /* 0x01C */
  FT_UFast count;                       /* 0x020 */
  FT_UFast lastIndex;                   /* 0x024 */
  CF2_HintRec edge[CF2_MAX_HINT_EDGES]; /* 0x028 */
} CF2_HintMapRec, *CF2_HintMap;
typedef struct CF2_GlyphPathRec_
{
  CF2_Font font;                    /* 0x000 */
  CF2_OutlineCallbacks callbacks;   /* 0x008 */
  unsigned char  unk0x010[0x1828];  /* 0x010 */
  CF2_HintMapRec firstHintMap;      /* 0x1838 */
  unsigned char  unk0x3060[0x1868]; /* 0x3060 */
  CF2_F16Dot16 scaleX;              /* 0x48C8 */
  CF2_F16Dot16 scaleC;              /* 0x48CC */
  unsigned char  unk0x48D0[0x4];    /* 0x48D0 */
  FT_Vector fractionalTranslation;  /* 0x48D4 */
  unsigned char  unk0x48DC[0x34];   /* 0x48DC */
  CF2_F16Dot16 miterLimit;          /* 0x4910 */
  CF2_F16Dot16 snapThreshold;       /* 0x4914 */
  unsigned char  unk0x4918[0x18];   /* 0x4918 */
  FT_Vector currentDS;              /* 0x4930 */
  unsigned char  unk0x4938[0xC];    /* 0x4938 */
  FT_Fast prevElemOp;               /* 0x4944 */
  FT_Vector prevElemP0;             /* 0x4948 */
  FT_Vector prevElemP1;             /* 0x4950 */
  FT_Vector prevElemP2;             /* 0x4958 */
  FT_Vector prevElemP3;             /* 0x4960 */
} CF2_GlyphPathRec, *CF2_GlyphPath;
struct CF2_FontRec_
{
  unsigned char  unk0x000[0x44];  /* 0x000 */
  CF2_Matrix outerTransform;      /* 0x044 */
  unsigned char  unk0x05C[0xA4];  /* 0x05C */
  FT_Bool hinted;                 /* 0x100 */
  unsigned char  unk0x101[0x18F]; /* 0x101 */
};

static __forceinline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{

  FT_Int64  ab = (FT_Int64)a_ * (FT_Int64)b_;

  /* this requires arithmetic right shift of signed numbers */
  return (FT_Long)( ( ab + 0x8000L - ( ab < 0 ) ) >> 16 );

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

// cf2_glyphpath_computeIntersection
// `__restrict` on `intersection` is not in FreeType's source; it says what link-time code generation knew. Proof that nothing else here
// overlaps it: this function has one call, 0x14098517A in 0x1409850E0 (cf2_glyphpath_pushPrevElem), and its address is taken nowhere in
// the image. That call passes the address of the caller's own local ptIntersect ([rbp-50h], `lea` at 0x14098515F, the only one), which
// goes to nothing else. u1, u2, v1 and v2 point into the glyph path, to the caller's local at [rbp-48h] and to a point that existed
// before the caller was entered; the glyph path itself is older than the caller too.
// 0x0000000140984E40
static __declspec(noinline) FT_Bool sub_0000000140984E40(CF2_GlyphPath glyphpath, const FT_Vector* u1, const FT_Vector* u2, const FT_Vector* v1, const FT_Vector* v2, FT_Vector* __restrict intersection)
{
    /*
     * Let `u' be a zero-based vector from the first segment, `v' from the
     * second segment.
     * Let `w 'be the zero-based vector from `u1' to `v1'.
     * `perp' is the `perpendicular dot product'; see
     * https://mathworld.wolfram.com/PerpDotProduct.html.
     * `s' is the parameter for the parametric line for the first segment
     * (`u').
     *
     * See notation in
     * http://softsurfer.com/Archive/algorithm_0104/algorithm_0104B.htm.
     * Calculations are done in 16.16, but must handle the squaring of
     * line lengths in character space.  We scale all vectors by 1/32 to
     * avoid overflow.  This allows values up to 4095 to be squared.  The
     * scale factor cancels in the divide.
     *
     * TODO: the scale factor could be computed from UnitsPerEm.
     *
     */

#define cf2_perp(a,b) ( FT_MulFix( a.x, b.y ) - FT_MulFix( a.y, b.x ) )

  /* round and divide by 32 */
#define CF2_CS_SCALE(x) ( ( (x) + 0x10 ) >> 5 )

    FT_Vector  u, v, w;      /* scaled vectors */
    CF2_Fixed  denominator, s;

    u.x = CF2_CS_SCALE( SUB_INT32( u2->x, u1->x ) );
    u.y = CF2_CS_SCALE( SUB_INT32( u2->y, u1->y ) );
    v.x = CF2_CS_SCALE( SUB_INT32( v2->x, v1->x ) );
    v.y = CF2_CS_SCALE( SUB_INT32( v2->y, v1->y ) );
    w.x = CF2_CS_SCALE( SUB_INT32( v1->x, u1->x ) );
    w.y = CF2_CS_SCALE( SUB_INT32( v1->y, u1->y ) );

    denominator = cf2_perp( u, v );

    if ( denominator == 0 )
      return FALSE;           /* parallel or coincident lines */

    s = FT_DivFix( cf2_perp( w, v ), denominator );

    intersection->x = ADD_INT32( u1->x,
                                 FT_MulFix( s, SUB_INT32( u2->x, u1->x ) ) );
    intersection->y = ADD_INT32( u1->y,
                                 FT_MulFix( s, SUB_INT32( u2->y, u1->y ) ) );

    /*
     * Special case snapping for horizontal and vertical lines.
     * This cleans up intersections and reduces problems with winding
     * order detection.
     * Sample case is sbc cd KozGoPr6N-Medium.otf 20 16685.
     * Note: these calculations are in character space.
     *
     */

    if ( u1->x == u2->x                                                &&
         cf2_fixedAbs( SUB_INT32( intersection->x,
                                  u1->x ) ) < glyphpath->snapThreshold )
      intersection->x = u1->x;
    if ( u1->y == u2->y                                                &&
         cf2_fixedAbs( SUB_INT32( intersection->y,
                                  u1->y ) ) < glyphpath->snapThreshold )
      intersection->y = u1->y;

    if ( v1->x == v2->x                                                &&
         cf2_fixedAbs( SUB_INT32( intersection->x,
                                  v1->x ) ) < glyphpath->snapThreshold )
      intersection->x = v1->x;
    if ( v1->y == v2->y                                                &&
         cf2_fixedAbs( SUB_INT32( intersection->y,
                                  v1->y ) ) < glyphpath->snapThreshold )
      intersection->y = v1->y;

    /* limit the intersection distance from midpoint of u2 and v1 */
    if ( cf2_fixedAbs( intersection->x - ADD_INT32( u2->x, v1->x ) / 2 ) >
           glyphpath->miterLimit                                           ||
         cf2_fixedAbs( intersection->y - ADD_INT32( u2->y, v1->y ) / 2 ) >
           glyphpath->miterLimit                                           )
      return FALSE;

    return TRUE;
  }

// cf2_hintmap_map
// 0x0000000140983F80
static __declspec(noinline) CF2_Fixed sub_0000000140983F80(CF2_HintMap hintmap, CF2_Fixed csCoord)
{
  if ( hintmap->count == 0 || ! hintmap->hinted )
  {
    /* there are no hints; use uniform scale and zero offset */
    return FT_MulFix( csCoord, hintmap->scale );
  }
  else
  {
    /* start linear search from last hit */
    CF2_UInt  i = hintmap->lastIndex;

    FT_ASSERT( hintmap->lastIndex < CF2_MAX_HINT_EDGES );

    /* search up */
    while ( i < hintmap->count - 1                  &&
            csCoord >= hintmap->edge[i + 1].csCoord )
      i += 1;

    /* search down */
    while ( i > 0 && csCoord < hintmap->edge[i].csCoord )
      i -= 1;

    hintmap->lastIndex = i;

    if ( i == 0 && csCoord < hintmap->edge[0].csCoord )
    {
      /* special case for points below first edge: use uniform scale */
      return ADD_INT32( FT_MulFix( SUB_INT32( csCoord,
                                              hintmap->edge[0].csCoord ),
                                   hintmap->scale ),
                        hintmap->edge[0].dsCoord );
    }
    else
    {
      /*
       * Note: entries with duplicate csCoord are allowed.
       * Use edge[i], the highest entry where csCoord >= entry[i].csCoord
       */
      return ADD_INT32( FT_MulFix( SUB_INT32( csCoord,
                                              hintmap->edge[i].csCoord ),
                                   hintmap->edge[i].scale ),
                        hintmap->edge[i].dsCoord );
    }
  }
}

// cf2_glyphpath_hintPoint
// 0x0000000140984D30
static __declspec(noinline) void sub_0000000140984D30(CF2_GlyphPath glyphpath, CF2_HintMap hintmap, FT_Vector* ppt, CF2_Fixed x, CF2_Fixed y)
{
  FT_Vector  pt;   /* hinted point in upright DS */

  pt.x = ADD_INT32( FT_MulFix( glyphpath->scaleX, x ),
                    FT_MulFix( glyphpath->scaleC, y ) );
  pt.y = sub_0000000140983F80( hintmap, y );

  ppt->x = ADD_INT32(
             FT_MulFix( glyphpath->font->outerTransform.a, pt.x ),
             ADD_INT32(
               FT_MulFix( glyphpath->font->outerTransform.c, pt.y ),
               glyphpath->fractionalTranslation.x ) );
  ppt->y = ADD_INT32(
             FT_MulFix( glyphpath->font->outerTransform.b, pt.x ),
             ADD_INT32(
               FT_MulFix( glyphpath->font->outerTransform.d, pt.y ),
               glyphpath->fractionalTranslation.y ) );
}

// 0x00000001409850E0
void sub_00000001409850E0(CF2_GlyphPath glyphpath, CF2_HintMap hintmap, FT_Vector* nextP0, FT_Vector nextP1, FT_Bool close)
{
  CF2_CallbackParamsRec  params;

  FT_Vector*  prevP0;
  FT_Vector*  prevP1;

  FT_Vector  intersection    = { 0, 0 };
  FT_Bool    useIntersection = FALSE;

  FT_ASSERT( glyphpath->prevElemOp == CF2_PathOpLineTo ||
             glyphpath->prevElemOp == CF2_PathOpCubeTo );

  if ( glyphpath->prevElemOp == CF2_PathOpLineTo )
  {
    prevP0 = &glyphpath->prevElemP0;
    prevP1 = &glyphpath->prevElemP1;
  }
  else
  {
    prevP0 = &glyphpath->prevElemP2;
    prevP1 = &glyphpath->prevElemP3;
  }

  /* optimization: if previous and next elements are offset by the same */
  /* amount, then there will be no gap, and no need to compute an       */
  /* intersection.                                                      */
  if ( prevP1->x != nextP0->x || prevP1->y != nextP0->y )
  {
    /* previous element does not join next element:             */
    /* adjust end point of previous element to the intersection */
    useIntersection = sub_0000000140984E40( glyphpath,
                                                         prevP0,
                                                         prevP1,
                                                         nextP0,
                                                         &nextP1,
                                                         &intersection );
    if ( useIntersection )
    {
      /* modify the last point of the cached element (either line or */
      /* curve)                                                      */
      *prevP1 = intersection;
    }
  }

  params.pt0 = glyphpath->currentDS;

  switch( glyphpath->prevElemOp )
  {
  case CF2_PathOpLineTo:
    params.op = CF2_PathOpLineTo;

    /* note: pt2 and pt3 are unused */

    if ( close )
    {
      /* use first hint map if closing */
      sub_0000000140984D30( glyphpath,
                               &glyphpath->firstHintMap,
                               &params.pt1,
                               glyphpath->prevElemP1.x,
                               glyphpath->prevElemP1.y );
    }
    else
    {
      sub_0000000140984D30( glyphpath,
                               hintmap,
                               &params.pt1,
                               glyphpath->prevElemP1.x,
                               glyphpath->prevElemP1.y );
    }

    /* output only non-zero length lines */
    if ( params.pt0.x != params.pt1.x || params.pt0.y != params.pt1.y )
    {
      glyphpath->callbacks->lineTo( glyphpath->callbacks, &params );

      glyphpath->currentDS = params.pt1;
    }
    break;

  case CF2_PathOpCubeTo:
    params.op = CF2_PathOpCubeTo;

    /* TODO: should we intersect the interior joins (p1-p2 and p2-p3)? */
    sub_0000000140984D30( glyphpath,
                             hintmap,
                             &params.pt1,
                             glyphpath->prevElemP1.x,
                             glyphpath->prevElemP1.y );
    sub_0000000140984D30( glyphpath,
                             hintmap,
                             &params.pt2,
                             glyphpath->prevElemP2.x,
                             glyphpath->prevElemP2.y );
    sub_0000000140984D30( glyphpath,
                             hintmap,
                             &params.pt3,
                             glyphpath->prevElemP3.x,
                             glyphpath->prevElemP3.y );

    glyphpath->callbacks->cubeTo( glyphpath->callbacks, &params );

    glyphpath->currentDS = params.pt3;

    break;
  }

  if ( !useIntersection || close )
  {
    /* insert connecting line between end of previous element and start */
    /* of current one                                                   */
    /* note: at the end of a subpath, we might do both, so use `nextP0' */
    /* before we change it, below                                       */

    if ( close )
    {
      /* if we are closing the subpath, then nextP0 is in the first     */
      /* hint zone                                                      */
      sub_0000000140984D30( glyphpath,
                               &glyphpath->firstHintMap,
                               &params.pt1,
                               nextP0->x,
                               nextP0->y );
    }
    else
    {
      sub_0000000140984D30( glyphpath,
                               hintmap,
                               &params.pt1,
                               nextP0->x,
                               nextP0->y );
    }

    if ( params.pt1.x != glyphpath->currentDS.x ||
         params.pt1.y != glyphpath->currentDS.y )
    {
      /* length is nonzero */
      params.op  = CF2_PathOpLineTo;
      params.pt0 = glyphpath->currentDS;

      /* note: pt2 and pt3 are unused */
      glyphpath->callbacks->lineTo( glyphpath->callbacks, &params );

      glyphpath->currentDS = params.pt1;
    }
  }

  if ( useIntersection )
  {
    /* return intersection point to caller */
    *nextP0 = intersection;
  }
}
