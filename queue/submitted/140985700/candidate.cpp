// cf2_glyphpath_lineTo from the published source of FreeType 2.9.1 (src/psaux/pshints.c, src/psaux/psintrp.c, src/base/ftcalc.c, src/psaux/pserror.c, src/psaux/psarrst.c, src/base/ftutil.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2007-2014 Adobe Systems Incorporated.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2006-2013 Adobe Systems Incorporated.
// Copyright 2007-2013 Adobe Systems Incorporated.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

enum
{
  FT_Err_Stack_Overflow = 0x82
};

extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

template <typename T>
inline T* cplusplus_typeof( T*, void* v ) { return static_cast<T*>( v ); }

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
#define TRUE   1
#define FALSE  0
#define FT_ASSERT( condition )  do { } while ( 0 )
#define cf2_perp( a, b )                                    \
          ( FT_MulFix( a.x, b.y ) - FT_MulFix( a.y, b.x ) )
#define CF2_CS_SCALE( x )         \
          ( ( (x) + 0x10 ) >> 5 )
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
#define cf2_fixedAbs( x )                                                \
          ( (x) < 0 ? NEG_INT32( x ) : (x) )
#define CF2_UInt  FT_UFast
#define ft_memset   memset
#define FT_MEM_SET( dest, byte, count )               \
          ft_memset( dest, byte, (FT_Offset)(count) )
#define FT_MEM_ZERO( dest, count )  FT_MEM_SET( dest, 0, count )
#define FT_ZERO( p )  FT_MEM_ZERO( p, sizeof ( *(p) ) )
#define CF2_SET_ERROR( error, e )              \
          cf2_setError( error, FT_Err_##e )
#define FT_TRACE( level, varformat )  do { } while ( 0 )
#define FT_TRACE7( varformat )  FT_TRACE( 7, varformat )
#define FT_TRACE4( varformat )  FT_TRACE( 4, varformat )
#define cf2_intToFixed( i )                                              \
          ( (CF2_Fixed)( (FT_UInt32)(i) << 16 ) )
#define FT_MIN( a, b )  ( (a) < (b) ? (a) : (b) )
#define cf2_fixedRound( x )                                              \
          ( (CF2_Fixed)( ( (FT_UInt32)(x) + 0x8000U ) & 0xFFFF0000UL ) )
#define FT_MAX( a, b )  ( (a) > (b) ? (a) : (b) )
#define FT_TRACE6( varformat )  FT_TRACE( 6, varformat )
#define FT_UNUSED( arg )  ( (arg) = (arg) )
#define cf2_fixedFloor( x )                                              \
          ( (CF2_Fixed)( (FT_UInt32)(x) & 0xFFFF0000UL ) )
#define cf2_fixedFraction( x )                                           \
          ( (x) - cf2_fixedFloor( x ) )
#define CF2_MIN_COUNTER  cf2_doubleToFixed( 0.5 )
#define LONG_MAX 2147483647L
#define FT_LONG_MAX    LONG_MAX
#define FT_MEM_SET_ERROR( cond )  ( (cond), error != 0 )
#define FT_ASSIGNP( p, val )  (p) = cplusplus_typeof( (p), (val) )
#define FT_ASSIGNP_INNER( p, exp )  FT_ASSIGNP( p, exp )
#define NULL  0
#define INT_MAX 2147483647
#define FT_INT_MAX    INT_MAX
#define FT_MEM_REALLOC( ptr, cursz, newsz )                        \
          FT_ASSIGNP_INNER( ptr, ft_mem_realloc( memory,           \
                                                 1,                \
                                                 (FT_Long)(cursz), \
                                                 (FT_Long)(newsz), \
                                                 (ptr),            \
                                                 &error ) )
#define FT_REALLOC( ptr, cursz, newsz )                           \
          FT_MEM_SET_ERROR( FT_MEM_REALLOC( ptr, cursz, newsz ) )
#define ft_memcpy   memcpy
#define FT_MEM_COPY( dest, source, count )              \
          ft_memcpy( dest, source, (FT_Offset)(count) )

enum
{
  FT_Err_Ok = 0,
  CF2_PathOpMoveTo = 1,
  CF2_PathOpLineTo = 2,
  CF2_PathOpCubeTo = 4,
  CF2_GhostBottom = 1,
  CF2_GhostTop = 2,
  CF2_PairBottom = 4,
  CF2_PairTop = 8,
  CF2_Locked = 0x10,
  CF2_Synthetic = 0x20,
  CF2_MAX_OTHERBLUES = 5,
  CF2_MAX_BLUES = 7,
  CF2_MAX_HINTS = 0x60,
  CF2_MAX_HINT_EDGES = 0xc0,
  FT_Err_Array_Too_Large = 0xa,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Invalid_Glyph_Format = 0x12,
  FT_Err_Out_Of_Memory = 0x40
};

typedef unsigned __int64 size_t;
typedef signed int FT_Int32;
typedef unsigned int FT_UInt32;
typedef int FT_Fast;
typedef unsigned int FT_UFast;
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
typedef unsigned char FT_Bool;
typedef unsigned char FT_Byte;
typedef signed int FT_Int;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef int FT_Error;
typedef void* FT_Pointer;
typedef size_t FT_Offset;
typedef FT_Int32 CF2_F16Dot16;
typedef struct CF2_ArrStackRec_
{
  FT_Memory memory; /* 0x000 */
  FT_Error* error;  /* 0x008 */
  size_t sizeItem;  /* 0x010 */
  size_t allocated; /* 0x018 */
  size_t chunk;     /* 0x020 */
  size_t count;     /* 0x028 */
  size_t totalSize; /* 0x030 */
  void* ptr;        /* 0x038 */
} CF2_ArrStackRec, *CF2_ArrStack;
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
  CF2_Callback_Type moveTo;     /* 0x000 */
  CF2_Callback_Type lineTo;     /* 0x008 */
  unsigned char  unk0x010[0x8]; /* 0x010 */
  CF2_Callback_Type cubeTo;     /* 0x018 */
  FT_Fast windingMomentum;      /* 0x020 */
  unsigned char  unk0x024[0x4]; /* 0x024 */
  FT_Memory memory;             /* 0x028 */
  FT_Error* error;              /* 0x030 */
};
struct CF2_HintRec_
{
  FT_UFast flags;               /* 0x000 */
  unsigned char  unk0x004[0x4]; /* 0x004 */
  size_t index;                 /* 0x008 */
  CF2_F16Dot16 csCoord;         /* 0x010 */
  CF2_F16Dot16 dsCoord;         /* 0x014 */
  CF2_F16Dot16 scale;           /* 0x018 */
  unsigned char  unk0x01C[0x4]; /* 0x01C */
};
typedef struct CF2_BlueRec_
{
  CF2_F16Dot16 csBottomEdge;    /* 0x000 */
  CF2_F16Dot16 csTopEdge;       /* 0x004 */
  unsigned char  unk0x008[0x4]; /* 0x008 */
  CF2_F16Dot16 dsFlatEdge;      /* 0x00C */
  FT_Bool bottomZone;           /* 0x010 */
  unsigned char  unk0x011[0x3]; /* 0x011 */
} CF2_BlueRec;
typedef struct CF2_BluesRec_
{
  CF2_F16Dot16 scale;                              /* 0x000 */
  FT_UFast count;                                  /* 0x004 */
  FT_Bool suppressOvershoot;                       /* 0x008 */
  FT_Bool doEmBoxHints;                            /* 0x009 */
  unsigned char  unk0x00A[0x6];                    /* 0x00A */
  CF2_F16Dot16 blueShift;                          /* 0x010 */
  CF2_F16Dot16 blueFuzz;                           /* 0x014 */
  unsigned char  unk0x018[0x8];                    /* 0x018 */
  CF2_HintRec emBoxTopEdge;                        /* 0x020 */
  CF2_HintRec emBoxBottomEdge;                     /* 0x040 */
  CF2_BlueRec zone[CF2_MAX_BLUES + CF2_MAX_OTHERBLUES]; /* 0x060 */
} CF2_BluesRec, *CF2_Blues;
typedef struct CF2_HintMaskRec_
{
  FT_Error* error;                         /* 0x000 */
  FT_Bool isValid;                         /* 0x008 */
  FT_Bool isNew;                           /* 0x009 */
  unsigned char  unk0x00A[0x6];            /* 0x00A */
  size_t bitCount;                         /* 0x010 */
  size_t byteCount;                        /* 0x018 */
  FT_Byte mask[( CF2_MAX_HINTS + 7 ) / 8]; /* 0x020 */
  unsigned char  unk0x02C[0x4];            /* 0x02C */
} CF2_HintMaskRec, *CF2_HintMask;
typedef struct CF2_StemHintRec_
{
  FT_Bool used;                 /* 0x000 */
  unsigned char  unk0x001[0x3]; /* 0x001 */
  CF2_F16Dot16 min;             /* 0x004 */
  CF2_F16Dot16 max;             /* 0x008 */
  CF2_F16Dot16 minDS;           /* 0x00C */
  CF2_F16Dot16 maxDS;           /* 0x010 */
} CF2_StemHintRec, *CF2_StemHint;
typedef struct CF2_HintMapRec_
{
  CF2_Font font;                          /* 0x000 */
  struct CF2_HintMapRec_* initialHintMap; /* 0x008 */
  CF2_ArrStack hintMoves;                 /* 0x010 */
  FT_Bool isValid;                        /* 0x018 */
  FT_Bool hinted;                         /* 0x019 */
  unsigned char  unk0x01A[0x2];           /* 0x01A */
  CF2_F16Dot16 scale;                     /* 0x01C */
  FT_UFast count;                         /* 0x020 */
  FT_UFast lastIndex;                     /* 0x024 */
  CF2_HintRec edge[CF2_MAX_HINT_EDGES];   /* 0x028 */
} CF2_HintMapRec, *CF2_HintMap;
typedef struct CF2_GlyphPathRec_
{
  CF2_Font font;                   /* 0x000 */
  CF2_OutlineCallbacks callbacks;  /* 0x008 */
  CF2_HintMapRec hintMap;          /* 0x010 */
  CF2_HintMapRec firstHintMap;     /* 0x1838 */
  CF2_HintMapRec initialHintMap;   /* 0x3060 */
  CF2_ArrStackRec hintMoves;       /* 0x4888 */
  CF2_F16Dot16 scaleX;             /* 0x48C8 */
  CF2_F16Dot16 scaleC;             /* 0x48CC */
  unsigned char  unk0x48D0[0x4];   /* 0x48D0 */
  FT_Vector fractionalTranslation; /* 0x48D4 */
  FT_Bool pathIsOpen;              /* 0x48DC */
  FT_Bool pathIsClosing;           /* 0x48DD */
  FT_Bool darken;                  /* 0x48DE */
  FT_Bool moveIsPending;           /* 0x48DF */
  CF2_ArrStack hStemHintArray;     /* 0x48E0 */
  CF2_ArrStack vStemHintArray;     /* 0x48E8 */
  CF2_HintMask hintMask;           /* 0x48F0 */
  CF2_F16Dot16 hintOriginY;        /* 0x48F8 */
  unsigned char  unk0x48FC[0x4];   /* 0x48FC */
  const CF2_BluesRec* blues;       /* 0x4900 */
  CF2_F16Dot16 xOffset;            /* 0x4908 */
  CF2_F16Dot16 yOffset;            /* 0x490C */
  CF2_F16Dot16 miterLimit;         /* 0x4910 */
  CF2_F16Dot16 snapThreshold;      /* 0x4914 */
  FT_Vector offsetStart0;          /* 0x4918 */
  FT_Vector offsetStart1;          /* 0x4920 */
  FT_Vector currentCS;             /* 0x4928 */
  FT_Vector currentDS;             /* 0x4930 */
  FT_Vector start;                 /* 0x4938 */
  FT_Bool elemIsQueued;            /* 0x4940 */
  unsigned char  unk0x4941[0x3];   /* 0x4941 */
  FT_Fast prevElemOp;              /* 0x4944 */
  FT_Vector prevElemP0;            /* 0x4948 */
  FT_Vector prevElemP1;            /* 0x4950 */
  FT_Vector prevElemP2;            /* 0x4958 */
  FT_Vector prevElemP3;            /* 0x4960 */
} CF2_GlyphPathRec, *CF2_GlyphPath;
struct CF2_FontRec_
{
  FT_Memory memory;              /* 0x000 */
  FT_Error error;                /* 0x008 */
  FT_Bool isT1;                  /* 0x00C */
  unsigned char  unk0x00D[0x37]; /* 0x00D */
  CF2_Matrix outerTransform;     /* 0x044 */
  unsigned char  unk0x05C[0xA4]; /* 0x05C */
  FT_Bool hinted;                /* 0x100 */
  unsigned char  unk0x101[0x2F]; /* 0x101 */
  CF2_F16Dot16 darkenY;          /* 0x130 */
  FT_Bool reverseWinding;        /* 0x134 */
  unsigned char  unk0x135[0x3];  /* 0x135 */
  CF2_BluesRec blues;            /* 0x138 */
  unsigned char  unk0x288[0x8];  /* 0x288 */
};
typedef struct CF2_HintMoveRec_
{
  size_t j;                     /* 0x000 */
  CF2_F16Dot16 moveUp;          /* 0x008 */
  unsigned char  unk0x00C[0x4]; /* 0x00C */
} CF2_HintMoveRec, *CF2_HintMove;

void sub_0000000140985700(CF2_GlyphPath glyphpath, CF2_F16Dot16 x, CF2_F16Dot16 y);   // 0x0000000140985700
// memset
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);   // 0x00000001414E2C00
// memcpy
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);   // 0x00000001414E2EA0

static __forceinline FT_Bool cf2_hintmask_isNew(const CF2_HintMask hintmask)
{
  return hintmask->isNew;
}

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

// cf2_glyphpath_computeOffset
// `__restrict` on `x` is not in FreeType's source; it says what link-time code generation knew. Proof that nothing else here overlaps it:
// the function has three calls and its address is taken nowhere in the image. 0x140985787 in 0x140985700 (cf2_glyphpath_lineTo) passes
// x at [rsp+88h] and y at [rsp+80h]; 0x1409858F1 in 0x1409858B0 (cf2_glyphpath_curveTo) passes x at [rsp+0A8h] and y at [rsp+0B0h];
// 0x140985937, there too, x at [rsp+0B8h] and y at [rsp+0A0h]. Each x is a 4-byte local of the caller whose address goes to nothing
// else, and y is another one. The only other memory touched is the glyph path, which is older than the caller.
// 0x0000000140985470
static __declspec(noinline) void sub_0000000140985470(CF2_GlyphPath glyphpath, CF2_Fixed x1, CF2_Fixed y1, CF2_Fixed x2, CF2_Fixed y2, CF2_Fixed* __restrict x, CF2_Fixed* y)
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

static __forceinline FT_Bool cf2_hintmap_isValid(const CF2_HintMap hintmap)
{
  return hintmap->isValid;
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

// cf2_glyphpath_pushPrevElem
// 0x00000001409850E0
static __declspec(noinline) void sub_00000001409850E0(CF2_GlyphPath glyphpath, CF2_HintMap hintmap, FT_Vector* nextP0, FT_Vector nextP1, FT_Bool close)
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

// cf2_glyphpath_closeOpenPath
void sub_0000000140985AC0(CF2_GlyphPath glyphpath);   // 0x0000000140985AC0
// iblis: differs FreeType prototype; this unit spells the record types its own way

static __forceinline void cf2_hintmask_init(CF2_HintMask hintmask, FT_Error* error)
{
  FT_ZERO( hintmask );

  hintmask->error = error;
}

static __forceinline FT_Bool cf2_hintmask_isValid(const CF2_HintMask hintmask)
{
  return hintmask->isValid;
}

static __forceinline void cf2_setError(FT_Error* error, FT_Error value)
{
  if ( error && !*error )
    *error = value;
}

static __forceinline size_t cf2_hintmask_setCounts(CF2_HintMask hintmask, size_t bitCount)
{
  if ( bitCount > CF2_MAX_HINTS )
  {
    /* total of h and v stems must be <= 96 */
    CF2_SET_ERROR( hintmask->error, Invalid_Glyph_Format );
    return 0;
  }

  hintmask->bitCount  = bitCount;
  hintmask->byteCount = ( hintmask->bitCount + 7 ) / 8;

  hintmask->isValid = TRUE;
  hintmask->isNew   = TRUE;

  return bitCount;
}

static __forceinline void cf2_hintmask_setAll(CF2_HintMask hintmask, size_t bitCount)
{
  size_t    i;
  CF2_UInt  mask = ( 1 << ( -(CF2_Int)bitCount & 7 ) ) - 1;

  /* initialize counts and isValid */
  if ( cf2_hintmask_setCounts( hintmask, bitCount ) == 0 )
    return;

  FT_ASSERT( hintmask->byteCount > 0 );
  FT_ASSERT( hintmask->byteCount <=
               sizeof ( hintmask->mask ) / sizeof ( hintmask->mask[0] ) );

  /* set mask to all ones */
  for ( i = 0; i < hintmask->byteCount; i++ )
    hintmask->mask[i] = 0xFF;

  /* clear unused bits                                              */
  /* bitCount -> mask, 0 -> 0, 1 -> 7f, 2 -> 3f, ... 6 -> 3, 7 -> 1 */
  hintmask->mask[hintmask->byteCount - 1] &= ~mask;
}

static __forceinline size_t cf2_arrstack_size(const CF2_ArrStack arrstack)
{
  FT_ASSERT( arrstack );

  return arrstack->count;
}

static __forceinline FT_Byte* cf2_hintmask_getMaskPtr(CF2_HintMask hintmask)
{
  return hintmask->mask;
}

static __forceinline void cf2_hint_initZero(CF2_Hint hint)
{
  FT_ZERO( hint );
}

static __forceinline FT_Bool cf2_hint_isValid(const CF2_Hint hint)
{
  return (FT_Bool)( hint->flags != 0 );
}

static __forceinline FT_Bool cf2_hint_isPairTop(const CF2_Hint hint)
{
  return (FT_Bool)( ( hint->flags & CF2_PairTop ) != 0 );
}

static __forceinline FT_Bool cf2_hint_isLocked(const CF2_Hint hint)
{
  return (FT_Bool)( ( hint->flags & CF2_Locked ) != 0 );
}

// cf2_hintmap_insertHint
void sub_00000001409843E0(CF2_HintMap hintmap, CF2_Hint bottomHintEdge, CF2_Hint topHintEdge);   // 0x00000001409843E0

static __forceinline void* cf2_arrstack_getPointer(const CF2_ArrStack arrstack, size_t idx)
{
  void*  newPtr;

  FT_ASSERT( arrstack );

  if ( idx >= arrstack->count )
  {
    /* overflow */
    CF2_SET_ERROR( arrstack->error, Stack_Overflow );
    idx = 0;    /* choose safe default */
  }

  newPtr = (FT_Byte*)arrstack->ptr + idx * arrstack->sizeItem;

  return newPtr;
}

static __forceinline FT_Bool cf2_hint_isTop(const CF2_Hint hint)
{
  return (FT_Bool)( ( hint->flags                    &
                      ( CF2_PairTop | CF2_GhostTop ) ) != 0 );
}

static __forceinline void cf2_hint_lock(CF2_Hint hint)
{
  hint->flags |= CF2_Locked;
}

static __forceinline void cf2_hint_init(CF2_Hint hint, const CF2_ArrStack stemHintArray, size_t indexStemHint, const CF2_Font font, CF2_Fixed hintOrigin, CF2_Fixed scale, FT_Bool bottom)
{
  CF2_Fixed               width;
  const CF2_StemHintRec*  stemHint;

  FT_ZERO( hint );

  stemHint = (const CF2_StemHintRec*)cf2_arrstack_getPointer(
                                       stemHintArray,
                                       indexStemHint );

  width = SUB_INT32( stemHint->max, stemHint->min );

  if ( width == cf2_intToFixed( -21 ) )
  {
    /* ghost bottom */

    if ( bottom )
    {
      hint->csCoord = stemHint->max;
      hint->flags   = CF2_GhostBottom;
    }
    else
      hint->flags = 0;
  }

  else if ( width == cf2_intToFixed( -20 ) )
  {
    /* ghost top */

    if ( bottom )
      hint->flags = 0;
    else
    {
      hint->csCoord = stemHint->min;
      hint->flags   = CF2_GhostTop;
    }
  }

  else if ( width < 0 )
  {
    /* inverted pair */

    /*
     * Hints with negative widths were produced by an early version of a
     * non-Adobe font tool.  The Type 2 spec allows edge (ghost) hints
     * with negative widths, but says
     *
     *   All other negative widths have undefined meaning.
     *
     * CoolType has a silent workaround that negates the hint width; for
     * permissive mode, we do the same here.
     *
     * Note: Such fonts cannot use ghost hints, but should otherwise work.
     * Note: Some poor hints in our faux fonts can produce negative
     *       widths at some blends.  For example, see a light weight of
     *       `u' in ASerifMM.
     *
     */
    if ( bottom )
    {
      hint->csCoord = stemHint->max;
      hint->flags   = CF2_PairBottom;
    }
    else
    {
      hint->csCoord = stemHint->min;
      hint->flags   = CF2_PairTop;
    }
  }

  else
  {
    /* normal pair */

    if ( bottom )
    {
      hint->csCoord = stemHint->min;
      hint->flags   = CF2_PairBottom;
    }
    else
    {
      hint->csCoord = stemHint->max;
      hint->flags   = CF2_PairTop;
    }
  }

  /* Now that ghost hints have been detected, adjust this edge for      */
  /* darkening.  Bottoms are not changed; tops are incremented by twice */
  /* `darkenY'.                                                         */
  if ( cf2_hint_isTop( hint ) )
    hint->csCoord = ADD_INT32( hint->csCoord, 2 * font->darkenY );

  hint->csCoord = ADD_INT32( hint->csCoord, hintOrigin );
  hint->scale   = scale;
  hint->index   = indexStemHint;   /* index in original stem hint array */

  /* if original stem hint has been used, use the same position */
  if ( hint->flags != 0 && stemHint->used )
  {
    if ( cf2_hint_isTop( hint ) )
      hint->dsCoord = stemHint->maxDS;
    else
      hint->dsCoord = stemHint->minDS;

    cf2_hint_lock( hint );
  }
  else
    hint->dsCoord = FT_MulFix( hint->csCoord, scale );
}

static __forceinline FT_Bool cf2_hint_isBottom(const CF2_Hint hint)
{
  return (FT_Bool)( ( hint->flags                          &
                      ( CF2_PairBottom | CF2_GhostBottom ) ) != 0 );
}

// cf2_blues_capture
FT_Bool sub_0000000140982AF0(const CF2_Blues blues, CF2_Hint bottomHintEdge, CF2_Hint topHintEdge);   // 0x0000000140982AF0
// iblis: differs FreeType prototype; this unit spells the record types its own way

static __forceinline void cf2_hintmap_dump(CF2_HintMap hintmap)
{
  FT_UNUSED( hintmap );
}

static __forceinline void cf2_arrstack_clear(CF2_ArrStack arrstack)
{
  FT_ASSERT( arrstack );

  arrstack->count = 0;
}

static __forceinline FT_Bool cf2_hint_isPair(const CF2_Hint hint)
{
  return (FT_Bool)( ( hint->flags                      &
                      ( CF2_PairBottom | CF2_PairTop ) ) != 0 );
}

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

// cf2_arrstack_setNumElements
FT_Bool sub_0000000140982380(CF2_ArrStack arrstack, size_t numElements);   // 0x0000000140982380
// iblis: differs FreeType prototype; this unit spells the record types its own way

static __forceinline void cf2_arrstack_push(CF2_ArrStack arrstack, const void* ptr)
{
  FT_ASSERT( arrstack );

  if ( arrstack->count == arrstack->allocated )
  {
    /* grow the buffer by one chunk */
    if ( !sub_0000000140982380(
           arrstack, arrstack->allocated + arrstack->chunk ) )
    {
      /* on error, ignore the push */
      return;
    }
  }

  FT_ASSERT( ptr );

  {
    size_t  offset = arrstack->count * arrstack->sizeItem;
    void*   newPtr = (FT_Byte*)arrstack->ptr + offset;

    FT_MEM_COPY( newPtr, ptr, arrstack->sizeItem );
    arrstack->count += 1;
  }
}

// cf2_hintmap_adjustHints
void sub_0000000140984080(CF2_HintMap hintmap);   // 0x0000000140984080

static __forceinline FT_Bool cf2_hint_isSynthetic(const CF2_Hint hint)
{
  return (FT_Bool)( ( hint->flags & CF2_Synthetic ) != 0 );
}

static __forceinline void cf2_hintmask_setNew(CF2_HintMask hintmask, FT_Bool val)
{
  hintmask->isNew = val;
}

// cf2_hintmap_build
void sub_00000001409845F0(CF2_HintMap hintmap, CF2_ArrStack hStemHintArray, CF2_ArrStack vStemHintArray, CF2_HintMask hintMask, CF2_Fixed hintOrigin, FT_Bool initialMap);   // 0x00000001409845F0
// iblis: differs FreeType prototype; this unit spells the record types its own way

static __forceinline void cf2_glyphpath_moveTo(CF2_GlyphPath glyphpath, CF2_Fixed x, CF2_Fixed y)
{
  sub_0000000140985AC0( glyphpath );

  /* save the parameters of the move for later, when we'll know how to */
  /* offset it;                                                        */
  /* also save last move point */
  glyphpath->currentCS.x = glyphpath->start.x = x;
  glyphpath->currentCS.y = glyphpath->start.y = y;

  glyphpath->moveIsPending = TRUE;

  /* ensure we have a valid map with current mask */
  if ( !cf2_hintmap_isValid( &glyphpath->hintMap ) ||
       cf2_hintmask_isNew( glyphpath->hintMask )   )
    sub_00000001409845F0( &glyphpath->hintMap,
                       glyphpath->hStemHintArray,
                       glyphpath->vStemHintArray,
                       glyphpath->hintMask,
                       glyphpath->hintOriginY,
                       FALSE );

  /* save a copy of current HintMap to use when drawing initial point */
  glyphpath->firstHintMap = glyphpath->hintMap;     /* structure copy */
}

// cf2_glyphpath_pushMove
void sub_0000000140985330(CF2_GlyphPath glyphpath, FT_Vector start);   // 0x0000000140985330
// iblis: differs FreeType prototype; this unit spells the record types its own way

// 0x0000000140985700
void sub_0000000140985700(CF2_GlyphPath glyphpath, CF2_Fixed x, CF2_Fixed y)
{
  CF2_Fixed  xOffset, yOffset;
  FT_Vector  P0, P1;
  FT_Bool    newHintMap;

  /*
   * New hints will be applied after sub_00000001409850E0 has run.
   * In case this is a synthesized closing line, any new hints should be
   * delayed until this path is closed (`cf2_hintmask_isNew' will be
   * called again before the next line or curve).
   */

  /* true if new hint map not on close */
  newHintMap = cf2_hintmask_isNew( glyphpath->hintMask ) &&
               !glyphpath->pathIsClosing;

  /*
   * Zero-length lines may occur in the charstring.  Because we cannot
   * compute darkening offsets or intersections from zero-length lines,
   * it is best to remove them and avoid artifacts.  However, zero-length
   * lines in CS at the start of a new hint map can generate non-zero
   * lines in DS due to hint substitution.  We detect a change in hint
   * map here and pass those zero-length lines along.
   */

  /*
   * Note: Find explicitly closed paths here with a conditional
   *       breakpoint using
   *
   *         !gp->pathIsClosing && gp->start.x == x && gp->start.y == y
   *
   */

  if ( glyphpath->currentCS.x == x &&
       glyphpath->currentCS.y == y &&
       !newHintMap                 )
    /*
     * Ignore zero-length lines in CS where the hint map is the same
     * because the line in DS will also be zero length.
     *
     * Ignore zero-length lines when we synthesize a closing line because
     * the close will be handled in cf2_glyphPath_pushPrevElem.
     */
    return;

  sub_0000000140985470( glyphpath,
                               glyphpath->currentCS.x,
                               glyphpath->currentCS.y,
                               x,
                               y,
                               &xOffset,
                               &yOffset );

  /* construct offset points */
  P0.x = ADD_INT32( glyphpath->currentCS.x, xOffset );
  P0.y = ADD_INT32( glyphpath->currentCS.y, yOffset );
  P1.x = ADD_INT32( x, xOffset );
  P1.y = ADD_INT32( y, yOffset );

  if ( glyphpath->moveIsPending )
  {
    /* emit offset 1st point as MoveTo */
    sub_0000000140985330( glyphpath, P0 );

    glyphpath->moveIsPending = FALSE;  /* adjust state machine */
    glyphpath->pathIsOpen    = TRUE;

    glyphpath->offsetStart1 = P1;              /* record second point */
  }

  if ( glyphpath->elemIsQueued )
  {
    FT_ASSERT( cf2_hintmap_isValid( &glyphpath->hintMap ) ||
               glyphpath->hintMap.count == 0              );

    sub_00000001409850E0( glyphpath,
                                &glyphpath->hintMap,
                                &P0,
                                P1,
                                FALSE );
  }

  /* queue the current element with offset points */
  glyphpath->elemIsQueued = TRUE;
  glyphpath->prevElemOp   = CF2_PathOpLineTo;
  glyphpath->prevElemP0   = P0;
  glyphpath->prevElemP1   = P1;

  /* update current map */
  if ( newHintMap )
    sub_00000001409845F0( &glyphpath->hintMap,
                       glyphpath->hStemHintArray,
                       glyphpath->vStemHintArray,
                       glyphpath->hintMask,
                       glyphpath->hintOriginY,
                       FALSE );

  glyphpath->currentCS.x = x;     /* pre-offset current point */
  glyphpath->currentCS.y = y;
}
