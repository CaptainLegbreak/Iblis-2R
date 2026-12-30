
// 0x1409843E0's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_1409843E0 {
// cf2_hintmap_insertHint from the published source of FreeType 2.9.1 (src/psaux/pshints.c, src/base/ftcalc.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2007-2014 Adobe Systems Incorporated.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define CF2_UInt  FT_UFast
#define TRUE   1
#define FT_ASSERT( condition )  do { } while ( 0 )
#define FALSE  0
#define CF2_Fixed  CF2_F16Dot16
#define ADD_INT32( a, b )                               \
          (FT_Int32)( (FT_UInt32)(a) + (FT_UInt32)(b) )
#define SUB_INT32( a, b )                               \
          (FT_Int32)( (FT_UInt32)(a) - (FT_UInt32)(b) )

enum
{
  CF2_PairTop = 8,
  CF2_Locked = 0x10,
  CF2_MAX_HINT_EDGES = 0xc0
};

typedef signed int FT_Int32;
typedef unsigned int FT_UInt32;
typedef unsigned int FT_UFast;
typedef __int64 FT_Int64;
typedef unsigned char FT_Bool;
typedef signed long FT_Long;
typedef FT_Int32 CF2_F16Dot16;
typedef struct CF2_HintRec_ CF2_HintRec, *CF2_Hint;
struct CF2_HintRec_
{
  FT_UFast flags;               /* 0x000 */
  unsigned char  unk0x004[0xC]; /* 0x004 */
  CF2_F16Dot16 csCoord;         /* 0x010 */
  CF2_F16Dot16 dsCoord;         /* 0x014 */
  CF2_F16Dot16 scale;           /* 0x018 */
  unsigned char  unk0x01C[0x4]; /* 0x01C */
};
typedef struct CF2_HintMapRec_
{
  unsigned char  unk0x000[0x8];           /* 0x000 */
  struct CF2_HintMapRec_* initialHintMap; /* 0x008 */
  unsigned char  unk0x010[0x8];           /* 0x010 */
  FT_Bool isValid;                        /* 0x018 */
  FT_Bool hinted;                         /* 0x019 */
  unsigned char  unk0x01A[0x2];           /* 0x01A */
  CF2_F16Dot16 scale;                     /* 0x01C */
  FT_UFast count;                         /* 0x020 */
  FT_UFast lastIndex;                     /* 0x024 */
  CF2_HintRec edge[CF2_MAX_HINT_EDGES];   /* 0x028 */
} CF2_HintMapRec, *CF2_HintMap;

static FT_Bool cf2_hint_isValid(const CF2_Hint hint)
{
  return (FT_Bool)( hint->flags != 0 );
}

static FT_Bool cf2_hint_isPairTop(const CF2_Hint hint)
{
  return (FT_Bool)( ( hint->flags & CF2_PairTop ) != 0 );
}

static FT_Bool cf2_hintmap_isValid(const CF2_HintMap hintmap)
{
  return hintmap->isValid;
}

static FT_Bool cf2_hint_isLocked(const CF2_Hint hint)
{
  return (FT_Bool)( ( hint->flags & CF2_Locked ) != 0 );
}

static __forceinline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{
    FT_Int64 ab = (FT_Int64)a_ * (FT_Int64)b_;
    return (FT_Long)( ( ab + 0x8000L - ( ab < 0 ) ) >> 16 );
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

// 0x00000001409843E0
static __declspec(noinline) void sub_00000001409843E0(CF2_HintMap hintmap, CF2_Hint bottomHintEdge, CF2_Hint topHintEdge)
{
  CF2_UInt  indexInsert;

  /* set default values, then check for edge hints */
  FT_Bool   isPair         = TRUE;
  CF2_Hint  firstHintEdge  = bottomHintEdge;
  CF2_Hint  secondHintEdge = topHintEdge;

  /* one or none of the input params may be invalid when dealing with */
  /* edge hints; at least one edge must be valid                      */
  FT_ASSERT( cf2_hint_isValid( bottomHintEdge ) ||
             cf2_hint_isValid( topHintEdge )    );

  /* determine how many and which edges to insert */
  if ( !cf2_hint_isValid( bottomHintEdge ) )
  {
    /* insert only the top edge */
    firstHintEdge = topHintEdge;
    isPair        = FALSE;
  }
  else if ( !cf2_hint_isValid( topHintEdge ) )
  {
    /* insert only the bottom edge */
    isPair = FALSE;
  }

  /* paired edges must be in proper order */
  if ( isPair                                         &&
       topHintEdge->csCoord < bottomHintEdge->csCoord )
    return;

  /* linear search to find index value of insertion point */
  indexInsert = 0;
  for ( ; indexInsert < hintmap->count; indexInsert++ )
  {
    if ( hintmap->edge[indexInsert].csCoord >= firstHintEdge->csCoord )
      break;
  }

  if ( isPair )
    ;

  /*
   * Discard any hints that overlap in character space.  Most often, this
   * is while building the initial map, where captured hints from all
   * zones are combined.  Define overlap to include hints that `touch'
   * (overlap zero).  Hiragino Sans/Gothic fonts have numerous hints that
   * touch.  Some fonts have non-ideographic glyphs that overlap our
   * synthetic hints.
   *
   * Overlap also occurs when darkening stem hints that are close.
   *
   */
  if ( indexInsert < hintmap->count )
  {
    /* we are inserting before an existing edge:    */
    /* verify that an existing edge is not the same */
    if ( hintmap->edge[indexInsert].csCoord == firstHintEdge->csCoord )
      return; /* ignore overlapping stem hint */

    /* verify that a new pair does not straddle the next edge */
    if ( isPair                                                        &&
         hintmap->edge[indexInsert].csCoord <= secondHintEdge->csCoord )
      return; /* ignore overlapping stem hint */

    /* verify that we are not inserting between paired edges */
    if ( cf2_hint_isPairTop( &hintmap->edge[indexInsert] ) )
      return; /* ignore overlapping stem hint */
  }

  /* recompute device space locations using initial hint map */
  if ( cf2_hintmap_isValid( hintmap->initialHintMap ) &&
       !cf2_hint_isLocked( firstHintEdge )            )
  {
    if ( isPair )
    {
      /* Use hint map to position the center of stem, and nominal scale */
      /* to position the two edges.  This preserves the stem width.     */
      CF2_Fixed  midpoint =
                   sub_0000000140983F80(
                     hintmap->initialHintMap,
                     ADD_INT32( secondHintEdge->csCoord,
                                firstHintEdge->csCoord ) / 2 );
      CF2_Fixed  halfWidth =
                   FT_MulFix( SUB_INT32( secondHintEdge->csCoord,
                                         firstHintEdge->csCoord ) / 2,
                              hintmap->scale );

      firstHintEdge->dsCoord  = SUB_INT32( midpoint, halfWidth );
      secondHintEdge->dsCoord = ADD_INT32( midpoint, halfWidth );
    }
    else
      firstHintEdge->dsCoord = sub_0000000140983F80( hintmap->initialHintMap,
                                                firstHintEdge->csCoord );
  }

  /*
   * Discard any hints that overlap in device space; this can occur
   * because locked hints have been moved to align with blue zones.
   *
   * TODO: Although we might correct this later during adjustment, we
   * don't currently have a way to delete a conflicting hint once it has
   * been inserted.  See v2.030 MinionPro-Regular, 12 ppem darkened,
   * initial hint map for second path, glyph 945 (the perispomeni (tilde)
   * in U+1F6E, Greek omega with psili and perispomeni).  Darkening is
   * 25.  Pair 667,747 initially conflicts in design space with top edge
   * 660.  This is because 667 maps to 7.87, and the top edge was
   * captured by a zone at 8.0.  The pair is later successfully inserted
   * in a zone without the top edge.  In this zone it is adjusted to 8.0,
   * and no longer conflicts with the top edge in design space.  This
   * means it can be included in yet a later zone which does have the top
   * edge hint.  This produces a small mismatch between the first and
   * last points of this path, even though the hint masks are the same.
   * The density map difference is tiny (1/256).
   *
   */

  if ( indexInsert > 0 )
  {
    /* we are inserting after an existing edge */
    if ( firstHintEdge->dsCoord < hintmap->edge[indexInsert - 1].dsCoord )
      return;
  }

  if ( indexInsert < hintmap->count )
  {
    /* we are inserting before an existing edge */
    if ( isPair )
    {
      if ( secondHintEdge->dsCoord > hintmap->edge[indexInsert].dsCoord )
        return;
    }
    else
    {
      if ( firstHintEdge->dsCoord > hintmap->edge[indexInsert].dsCoord )
        return;
    }
  }

  /* make room to insert */
  {
    CF2_UInt  iSrc = hintmap->count - 1;
    CF2_UInt  iDst = isPair ? hintmap->count + 1 : hintmap->count;

    CF2_UInt  count = hintmap->count - indexInsert;

    if ( iDst >= CF2_MAX_HINT_EDGES )
    {
      return;
    }

    while ( count-- )
      hintmap->edge[iDst--] = hintmap->edge[iSrc--];

    /* insert first edge */
    hintmap->edge[indexInsert] = *firstHintEdge;         /* copy struct */
    hintmap->count            += 1;

    if ( isPair )
    {
      /* insert second edge */
      hintmap->edge[indexInsert + 1] = *secondHintEdge;  /* copy struct */
      hintmap->count                += 1;

    }
  }

  return;
}
}
// cf2_hintmap_build from the published source of FreeType 2.9.1 (src/psaux/pshints.c, src/base/ftcalc.c, src/psaux/psintrp.c, src/psaux/pserror.c, src/psaux/psarrst.c, src/base/ftutil.c),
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
#define ft_memset   memset
#define FT_MEM_SET( dest, byte, count )               \
          ft_memset( dest, byte, (FT_Offset)(count) )
#define FT_MEM_ZERO( dest, count )  FT_MEM_SET( dest, 0, count )
#define FT_ZERO( p )  FT_MEM_ZERO( p, sizeof ( *(p) ) )
#define TRUE   1
#define CF2_UInt  FT_UFast
#define CF2_Int   FT_Fast
#define CF2_SET_ERROR( error, e )              \
          cf2_setError( error, FT_Err_##e )
#define FT_ASSERT( condition )  do { } while ( 0 )
#define FALSE  0
#define FT_TRACE( level, varformat )  do { } while ( 0 )
#define FT_TRACE7( varformat )  FT_TRACE( 7, varformat )
#define ADD_INT32( a, b )                               \
          (FT_Int32)( (FT_UInt32)(a) + (FT_UInt32)(b) )
#define SUB_INT32( a, b )                               \
          (FT_Int32)( (FT_UInt32)(a) - (FT_UInt32)(b) )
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
#define cf2_doubleToFixed( f )                                           \
          ( (CF2_Fixed)( (f) * 65536.0 + 0.5 ) )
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
typedef unsigned __int64 size_t;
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
typedef struct CF2_FontRec_ CF2_FontRec, *CF2_Font;
typedef struct CF2_HintRec_ CF2_HintRec, *CF2_Hint;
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
struct CF2_FontRec_
{
  FT_Memory memory;              /* 0x000 */
  FT_Error error;                /* 0x008 */
  FT_Bool isT1;                  /* 0x00C */
  unsigned char  unk0x00D[0xF3]; /* 0x00D */
  FT_Bool hinted;                /* 0x100 */
  unsigned char  unk0x101[0x2F]; /* 0x101 */
  CF2_F16Dot16 darkenY;          /* 0x130 */
  unsigned char  unk0x134[0x4];  /* 0x134 */
  CF2_BluesRec blues;            /* 0x138 */
  unsigned char  unk0x288[0x8];  /* 0x288 */
};
typedef struct CF2_HintMoveRec_
{
  size_t j;                     /* 0x000 */
  CF2_F16Dot16 moveUp;          /* 0x008 */
  unsigned char  unk0x00C[0x4]; /* 0x00C */
} CF2_HintMoveRec, *CF2_HintMove;

void sub_00000001409845F0(CF2_HintMap hintmap, CF2_ArrStack hStemHintArray, CF2_ArrStack vStemHintArray, CF2_HintMask hintMask, CF2_F16Dot16 hintOrigin, FT_Bool initialMap);   // 0x00000001409845F0

static __forceinline FT_Bool cf2_hintmap_isValid(const CF2_HintMap hintmap)
{
  return hintmap->isValid;
}

static __forceinline void cf2_hintmask_init(CF2_HintMask hintmask, FT_Error* error)
{
  FT_ZERO( hintmask );

  hintmask->error = error;
}

static __forceinline FT_Bool cf2_hintmask_isValid(const CF2_HintMask hintmask)
{
  return hintmask->isValid;
}

static __forceinline void cf2_setError(FT_Error* error, FT_Error value);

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

static __forceinline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{

  FT_Int64  ab = (FT_Int64)a_ * (FT_Int64)b_;

  /* this requires arithmetic right shift of signed numbers */
  return (FT_Long)( ( ab + 0x8000L - ( ab < 0 ) ) >> 16 );

}

static __forceinline CF2_Fixed cf2_hintmap_map(CF2_HintMap hintmap, CF2_Fixed csCoord)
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

// cf2_hintmap_insertHint
__forceinline void call_1409843E0(CF2_HintMap a0, CF2_Hint a1, CF2_Hint a2) { callee_1409843E0::sub_00000001409843E0((callee_1409843E0::CF2_HintMap)a0, (callee_1409843E0::CF2_Hint)a1, (callee_1409843E0::CF2_Hint)a2); }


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
// 0x0000000140982AF0
static __declspec(noinline) FT_Bool sub_0000000140982AF0(const CF2_Blues blues, CF2_Hint bottomHintEdge, CF2_Hint topHintEdge)
{
  /* TODO: validate? */
  CF2_Fixed  csFuzz = blues->blueFuzz;

  /* new position of captured edge */
  CF2_Fixed  dsNew;

  /* amount that hint is moved when positioned */
  CF2_Fixed  dsMove = 0;

  FT_Bool   captured = FALSE;
  CF2_UInt  i;

  /* assert edge flags are consistent */
  FT_ASSERT( !cf2_hint_isTop( bottomHintEdge ) &&
             !cf2_hint_isBottom( topHintEdge ) );

  /* TODO: search once without blue fuzz for compatibility with coretype? */
  for ( i = 0; i < blues->count; i++ )
  {
    if ( blues->zone[i].bottomZone           &&
         cf2_hint_isBottom( bottomHintEdge ) )
    {
      if ( SUB_INT32( blues->zone[i].csBottomEdge, csFuzz ) <=
             bottomHintEdge->csCoord                           &&
           bottomHintEdge->csCoord <=
             ADD_INT32( blues->zone[i].csTopEdge, csFuzz )     )
      {
        /* bottom edge captured by bottom zone */

        if ( blues->suppressOvershoot )
          dsNew = blues->zone[i].dsFlatEdge;

        else if ( SUB_INT32( blues->zone[i].csTopEdge,
                             bottomHintEdge->csCoord ) >=
                    blues->blueShift )
        {
          /* guarantee minimum of 1 pixel overshoot */
          dsNew = FT_MIN(
                    cf2_fixedRound( bottomHintEdge->dsCoord ),
                    blues->zone[i].dsFlatEdge - cf2_intToFixed( 1 ) );
        }

        else
        {
          /* simply round captured edge */
          dsNew = cf2_fixedRound( bottomHintEdge->dsCoord );
        }

        dsMove   = SUB_INT32( dsNew, bottomHintEdge->dsCoord );
        captured = TRUE;

        break;
      }
    }

    if ( !blues->zone[i].bottomZone && cf2_hint_isTop( topHintEdge ) )
    {
      if ( SUB_INT32( blues->zone[i].csBottomEdge, csFuzz ) <=
             topHintEdge->csCoord                              &&
           topHintEdge->csCoord <=
             ADD_INT32( blues->zone[i].csTopEdge, csFuzz )     )
      {
        /* top edge captured by top zone */

        if ( blues->suppressOvershoot )
          dsNew = blues->zone[i].dsFlatEdge;

        else if ( SUB_INT32( topHintEdge->csCoord,
                             blues->zone[i].csBottomEdge ) >=
                    blues->blueShift )
        {
          /* guarantee minimum of 1 pixel overshoot */
          dsNew = FT_MAX(
                    cf2_fixedRound( topHintEdge->dsCoord ),
                    blues->zone[i].dsFlatEdge + cf2_intToFixed( 1 ) );
        }

        else
        {
          /* simply round captured edge */
          dsNew = cf2_fixedRound( topHintEdge->dsCoord );
        }

        dsMove   = SUB_INT32( dsNew, topHintEdge->dsCoord );
        captured = TRUE;

        break;
      }
    }
  }

  if ( captured )
  {
    /* move both edges and flag them `locked' */
    if ( cf2_hint_isValid( bottomHintEdge ) )
    {
      bottomHintEdge->dsCoord = ADD_INT32( bottomHintEdge->dsCoord,
                                           dsMove );
      cf2_hint_lock( bottomHintEdge );
    }

    if ( cf2_hint_isValid( topHintEdge ) )
    {
      topHintEdge->dsCoord = ADD_INT32( topHintEdge->dsCoord, dsMove );
      cf2_hint_lock( topHintEdge );
    }
  }

  return captured;
}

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

// cf2_arrstack_setNumElements
// 0x0000000140982380
static __declspec(noinline) FT_Bool sub_0000000140982380(CF2_ArrStack arrstack, size_t numElements)
{
  FT_ASSERT( arrstack );

  {
    FT_Error   error  = FT_Err_Ok;        /* for FT_REALLOC */
    FT_Memory  memory = arrstack->memory; /* for FT_REALLOC */

    size_t  newSize = numElements * arrstack->sizeItem;

    if ( numElements > FT_LONG_MAX / arrstack->sizeItem )
      goto exit;

    FT_ASSERT( newSize > 0 );   /* avoid realloc with zero size */

    if ( !FT_REALLOC( arrstack->ptr, arrstack->totalSize, newSize ) )
    {
      arrstack->allocated = numElements;
      arrstack->totalSize = newSize;

      if ( arrstack->count > numElements )
      {
        /* we truncated the list! */
        CF2_SET_ERROR( arrstack->error, Stack_Overflow );
        arrstack->count = numElements;
        return FALSE;
      }

      return TRUE;     /* success */
    }
  }

exit:
  /* if there's not already an error, store this one */
  CF2_SET_ERROR( arrstack->error, Out_Of_Memory );

  return FALSE;
}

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

// cf2_hintmap_adjustHints
// 0x0000000140984080
static __declspec(noinline) void sub_0000000140984080(CF2_HintMap hintmap)
{
  size_t  i, j;

  cf2_arrstack_clear( hintmap->hintMoves );      /* working storage */

  /*
   * First pass is bottom-up (font hint order) without look-ahead.
   * Locked edges are already adjusted.
   * Unlocked edges begin with dsCoord from `initialHintMap'.
   * Save edges that are not optimally adjusted in `hintMoves' array,
   * and process them in second pass.
   */

  for ( i = 0; i < hintmap->count; i++ )
  {
    FT_Bool  isPair = cf2_hint_isPair( &hintmap->edge[i] );

    /* index of upper edge (same value for ghost hint) */
    j = isPair ? i + 1 : i;

    FT_ASSERT( j < hintmap->count );
    FT_ASSERT( cf2_hint_isValid( &hintmap->edge[i] ) );
    FT_ASSERT( cf2_hint_isValid( &hintmap->edge[j] ) );
    FT_ASSERT( cf2_hint_isLocked( &hintmap->edge[i] ) ==
                 cf2_hint_isLocked( &hintmap->edge[j] ) );

    if ( !cf2_hint_isLocked( &hintmap->edge[i] ) )
    {
      /* hint edge is not locked, we can adjust it */
      CF2_Fixed  fracDown = cf2_fixedFraction( hintmap->edge[i].dsCoord );
      CF2_Fixed  fracUp   = cf2_fixedFraction( hintmap->edge[j].dsCoord );

      /* calculate all four possibilities; moves down are negative */
      CF2_Fixed  downMoveDown = 0 - fracDown;
      CF2_Fixed  upMoveDown   = 0 - fracUp;
      CF2_Fixed  downMoveUp   = ( fracDown == 0 )
                                  ? 0
                                  : cf2_intToFixed( 1 ) - fracDown;
      CF2_Fixed  upMoveUp     = ( fracUp == 0 )
                                  ? 0
                                  : cf2_intToFixed( 1 ) - fracUp;

      /* smallest move up */
      CF2_Fixed  moveUp   = FT_MIN( downMoveUp, upMoveUp );
      /* smallest move down */
      CF2_Fixed  moveDown = FT_MAX( downMoveDown, upMoveDown );

      /* final amount to move edge or edge pair */
      CF2_Fixed  move;

      CF2_Fixed  downMinCounter = CF2_MIN_COUNTER;
      CF2_Fixed  upMinCounter   = CF2_MIN_COUNTER;
      FT_Bool    saveEdge       = FALSE;

      /* minimum counter constraint doesn't apply when adjacent edges */
      /* are synthetic                                                */
      /* TODO: doesn't seem a big effect; for now, reduce the code    */

      /* is there room to move up?                                    */
      /* there is if we are at top of array or the next edge is at or */
      /* beyond proposed move up?                                     */
      if ( j >= hintmap->count - 1                ||
           hintmap->edge[j + 1].dsCoord >=
             ADD_INT32( hintmap->edge[j].dsCoord,
                        moveUp + upMinCounter )   )
      {
        /* there is room to move up; is there also room to move down? */
        if ( i == 0                                   ||
             hintmap->edge[i - 1].dsCoord <=
               ADD_INT32( hintmap->edge[i].dsCoord,
                          moveDown - downMinCounter ) )
        {
          /* move smaller absolute amount */
          move = ( -moveDown < moveUp ) ? moveDown : moveUp;  /* optimum */
        }
        else
          move = moveUp;
      }
      else
      {
        /* is there room to move down? */
        if ( i == 0                                   ||
             hintmap->edge[i - 1].dsCoord <=
               ADD_INT32( hintmap->edge[i].dsCoord,
                          moveDown - downMinCounter ) )
        {
          move     = moveDown;
          /* true if non-optimum move */
          saveEdge = (FT_Bool)( moveUp < -moveDown );
        }
        else
        {
          /* no room to move either way without overlapping or reducing */
          /* the counter too much                                       */
          move     = 0;
          saveEdge = TRUE;
        }
      }

      /* Identify non-moves and moves down that aren't optimal, and save */
      /* them for second pass.                                           */
      /* Do this only if there is an unlocked edge above (which could    */
      /* possibly move).                                                 */
      if ( saveEdge                                    &&
           j < hintmap->count - 1                      &&
           !cf2_hint_isLocked( &hintmap->edge[j + 1] ) )
      {
        CF2_HintMoveRec  savedMove;

        savedMove.j      = j;
        /* desired adjustment in second pass */
        savedMove.moveUp = moveUp - move;

        cf2_arrstack_push( hintmap->hintMoves, &savedMove );
      }

      /* move the edge(s) */
      hintmap->edge[i].dsCoord = ADD_INT32( hintmap->edge[i].dsCoord,
                                            move );
      if ( isPair )
        hintmap->edge[j].dsCoord = ADD_INT32( hintmap->edge[j].dsCoord,
                                              move );
    }

    /* assert there are no overlaps in device space */
    FT_ASSERT( i == 0                                                   ||
               hintmap->edge[i - 1].dsCoord <= hintmap->edge[i].dsCoord );
    FT_ASSERT( i < j                                                ||
               hintmap->edge[i].dsCoord <= hintmap->edge[j].dsCoord );

    /* adjust the scales, avoiding divide by zero */
    if ( i > 0 )
    {
      if ( hintmap->edge[i].csCoord != hintmap->edge[i - 1].csCoord )
        hintmap->edge[i - 1].scale =
          FT_DivFix( SUB_INT32( hintmap->edge[i].dsCoord,
                                hintmap->edge[i - 1].dsCoord ),
                     SUB_INT32( hintmap->edge[i].csCoord,
                                hintmap->edge[i - 1].csCoord ) );
    }

    if ( isPair )
    {
      if ( hintmap->edge[j].csCoord != hintmap->edge[j - 1].csCoord )
        hintmap->edge[j - 1].scale =
          FT_DivFix( SUB_INT32( hintmap->edge[j].dsCoord,
                                hintmap->edge[j - 1].dsCoord ),
                     SUB_INT32( hintmap->edge[j].csCoord,
                                hintmap->edge[j - 1].csCoord ) );

      i += 1;     /* skip upper edge on next loop */
    }
  }

  /* second pass tries to move non-optimal hints up, in case there is */
  /* room now                                                         */
  for ( i = cf2_arrstack_size( hintmap->hintMoves ); i > 0; i-- )
  {
    CF2_HintMove  hintMove = (CF2_HintMove)
                    cf2_arrstack_getPointer( hintmap->hintMoves, i - 1 );

    j = hintMove->j;

    /* this was tested before the push, above */
    FT_ASSERT( j < hintmap->count - 1 );

    /* is there room to move up? */
    if ( hintmap->edge[j + 1].dsCoord >=
           ADD_INT32( hintmap->edge[j].dsCoord,
                      hintMove->moveUp + CF2_MIN_COUNTER ) )
    {
      /* there is more room now, move edge up */
      hintmap->edge[j].dsCoord = ADD_INT32( hintmap->edge[j].dsCoord,
                                            hintMove->moveUp );

      if ( cf2_hint_isPair( &hintmap->edge[j] ) )
      {
        FT_ASSERT( j > 0 );
        hintmap->edge[j - 1].dsCoord =
          ADD_INT32( hintmap->edge[j - 1].dsCoord, hintMove->moveUp );
      }
    }
  }
}

static __forceinline FT_Bool cf2_hint_isSynthetic(const CF2_Hint hint)
{
  return (FT_Bool)( ( hint->flags & CF2_Synthetic ) != 0 );
}

static __forceinline void cf2_hintmask_setNew(CF2_HintMask hintmask, FT_Bool val)
{
  hintmask->isNew = val;
}

// 0x00000001409845F0
void sub_00000001409845F0(CF2_HintMap hintmap, CF2_ArrStack hStemHintArray, CF2_ArrStack vStemHintArray, CF2_HintMask hintMask, CF2_Fixed hintOrigin, FT_Bool initialMap)
{
  FT_Byte*  maskPtr;

  CF2_Font         font = hintmap->font;
  CF2_HintMaskRec  tempHintMask;

  size_t   bitCount, i;
  FT_Byte  maskByte;

  /* check whether initial map is constructed */
  if ( !initialMap && !cf2_hintmap_isValid( hintmap->initialHintMap ) )
  {
    /* make recursive call with initialHintMap and temporary mask; */
    /* temporary mask will get all bits set, below */
    cf2_hintmask_init( &tempHintMask, hintMask->error );
    sub_00000001409845F0( hintmap->initialHintMap,
                       hStemHintArray,
                       vStemHintArray,
                       &tempHintMask,
                       hintOrigin,
                       TRUE );
  }

  if ( !cf2_hintmask_isValid( hintMask ) )
  {
    /* without a hint mask, assume all hints are active */
    cf2_hintmask_setAll( hintMask,
                         cf2_arrstack_size( hStemHintArray ) +
                           cf2_arrstack_size( vStemHintArray ) );
    if ( !cf2_hintmask_isValid( hintMask ) )
    {
      if ( font->isT1 )
      {
        /* no error, just continue unhinted */
        *hintMask->error = FT_Err_Ok;
        hintmap->hinted  = FALSE;
      }
      return;                   /* too many stem hints */
    }
  }

  /* begin by clearing the map */
  hintmap->count     = 0;
  hintmap->lastIndex = 0;

  /* make a copy of the hint mask so we can modify it */
  tempHintMask = *hintMask;
  maskPtr      = cf2_hintmask_getMaskPtr( &tempHintMask );

  /* use the hStem hints only, which are first in the mask */
  bitCount = cf2_arrstack_size( hStemHintArray );

  /* Defense-in-depth.  Should never return here. */
  if ( bitCount > hintMask->bitCount )
    return;

  /* synthetic embox hints get highest priority */
  if ( font->blues.doEmBoxHints )
  {
    CF2_HintRec  dummy;

    cf2_hint_initZero( &dummy );   /* invalid hint map element */

    /* ghost bottom */
    call_1409843E0( hintmap,
                            &font->blues.emBoxBottomEdge,
                            &dummy );
    /* ghost top */
    call_1409843E0( hintmap,
                            &dummy,
                            &font->blues.emBoxTopEdge );
  }

  /* insert hints captured by a blue zone or already locked (higher */
  /* priority)                                                      */
  for ( i = 0, maskByte = 0x80; i < bitCount; i++ )
  {
    if ( maskByte & *maskPtr )
    {
      /* expand StemHint into two `CF2_Hint' elements */
      CF2_HintRec  bottomHintEdge, topHintEdge;

      cf2_hint_init( &bottomHintEdge,
                     hStemHintArray,
                     i,
                     font,
                     hintOrigin,
                     hintmap->scale,
                     TRUE /* bottom */ );
      cf2_hint_init( &topHintEdge,
                     hStemHintArray,
                     i,
                     font,
                     hintOrigin,
                     hintmap->scale,
                     FALSE /* top */ );

      if ( cf2_hint_isLocked( &bottomHintEdge ) ||
           cf2_hint_isLocked( &topHintEdge )    ||
           sub_0000000140982AF0( &font->blues,
                              &bottomHintEdge,
                              &topHintEdge )   )
      {
        /* insert captured hint into map */
        call_1409843E0( hintmap, &bottomHintEdge, &topHintEdge );

        *maskPtr &= ~maskByte;      /* turn off the bit for this hint */
      }
    }

    if ( ( i & 7 ) == 7 )
    {
      /* move to next mask byte */
      maskPtr++;
      maskByte = 0x80;
    }
    else
      maskByte >>= 1;
  }

  /* initial hint map includes only captured hints plus maybe one at 0 */

  /*
   * TODO: There is a problem here because we are trying to build a
   *       single hint map containing all captured hints.  It is
   *       possible for there to be conflicts between captured hints,
   *       either because of darkening or because the hints are in
   *       separate hint zones (we are ignoring hint zones for the
   *       initial map).  An example of the latter is MinionPro-Regular
   *       v2.030 glyph 883 (Greek Capital Alpha with Psili) at 15ppem.
   *       A stem hint for the psili conflicts with the top edge hint
   *       for the base character.  The stem hint gets priority because
   *       of its sort order.  In glyph 884 (Greek Capital Alpha with
   *       Psili and Oxia), the top of the base character gets a stem
   *       hint, and the psili does not.  This creates different initial
   *       maps for the two glyphs resulting in different renderings of
   *       the base character.  Will probably defer this either as not
   *       worth the cost or as a font bug.  I don't think there is any
   *       good reason for an accent to be captured by an alignment
   *       zone.  -darnold 2/12/10
   */

  if ( initialMap )
  {
    /* Apply a heuristic that inserts a point for (0,0), unless it's     */
    /* already covered by a mapping.  This locks the baseline for glyphs */
    /* that have no baseline hints.                                      */

    if ( hintmap->count == 0                           ||
         hintmap->edge[0].csCoord > 0                  ||
         hintmap->edge[hintmap->count - 1].csCoord < 0 )
    {
      /* all edges are above 0 or all edges are below 0; */
      /* construct a locked edge hint at 0               */

      CF2_HintRec  edge, invalid;

      cf2_hint_initZero( &edge );

      edge.flags = CF2_GhostBottom |
                   CF2_Locked      |
                   CF2_Synthetic;
      edge.scale = hintmap->scale;

      cf2_hint_initZero( &invalid );
      call_1409843E0( hintmap, &edge, &invalid );
    }
  }
  else
  {
    /* insert remaining hints */

    maskPtr = cf2_hintmask_getMaskPtr( &tempHintMask );

    for ( i = 0, maskByte = 0x80; i < bitCount; i++ )
    {
      if ( maskByte & *maskPtr )
      {
        CF2_HintRec  bottomHintEdge, topHintEdge;

        cf2_hint_init( &bottomHintEdge,
                       hStemHintArray,
                       i,
                       font,
                       hintOrigin,
                       hintmap->scale,
                       TRUE /* bottom */ );
        cf2_hint_init( &topHintEdge,
                       hStemHintArray,
                       i,
                       font,
                       hintOrigin,
                       hintmap->scale,
                       FALSE /* top */ );

        call_1409843E0( hintmap, &bottomHintEdge, &topHintEdge );
      }

      if ( ( i & 7 ) == 7 )
      {
        /* move to next mask byte */
        maskPtr++;
        maskByte = 0x80;
      }
      else
        maskByte >>= 1;
    }
  }

  FT_TRACE6(( initialMap ? "flags: [p]air [g]host [t]op "
                           "[b]ottom [L]ocked [S]ynthetic\n"
                           "Initial hintmap\n"
                         : "Hints:\n" ));
  cf2_hintmap_dump( hintmap );

  /*
   * Note: The following line is a convenient place to break when
   *       debugging hinting.  Examine `hintmap->edge' for the list of
   *       enabled hints, then step over the call to see the effect of
   *       adjustment.  We stop here first on the recursive call that
   *       creates the initial map, and then on each counter group and
   *       hint zone.
   */

  /* adjust positions of hint edges that are not locked to blue zones */
  sub_0000000140984080( hintmap );

  FT_TRACE6(( "(adjusted)\n" ));
  cf2_hintmap_dump( hintmap );

  /* save the position of all hints that were used in this hint map; */
  /* if we use them again, we'll locate them in the same position    */
  if ( !initialMap )
  {
    for ( i = 0; i < hintmap->count; i++ )
    {
      if ( !cf2_hint_isSynthetic( &hintmap->edge[i] ) )
      {
        /* Note: include both valid and invalid edges            */
        /* Note: top and bottom edges are copied back separately */
        CF2_StemHint  stemhint = (CF2_StemHint)
                        cf2_arrstack_getPointer( hStemHintArray,
                                                 hintmap->edge[i].index );

        if ( cf2_hint_isTop( &hintmap->edge[i] ) )
          stemhint->maxDS = hintmap->edge[i].dsCoord;
        else
          stemhint->minDS = hintmap->edge[i].dsCoord;

        stemhint->used = TRUE;
      }
    }
  }

  /* hint map is ready to use */
  hintmap->isValid = TRUE;

  /* remember this mask has been used */
  cf2_hintmask_setNew( hintMask, FALSE );
}
