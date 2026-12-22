// cf2_hintmap_adjustHints from the published source of FreeType 2.9.1 (src/psaux/pshints.c, src/psaux/psarrst.c, src/base/ftcalc.c, src/psaux/pserror.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2007-2014 Adobe Systems Incorporated.
// Copyright 2007-2013 Adobe Systems Incorporated.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2006-2013 Adobe Systems Incorporated.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);

#define FT_ASSERT( condition )  do { } while ( 0 )
#define CF2_Fixed  CF2_F16Dot16
#define cf2_fixedFloor( x )                                              \
          ( (CF2_Fixed)( (FT_UInt32)(x) & 0xFFFF0000UL ) )
#define cf2_fixedFraction( x )                                           \
          ( (x) - cf2_fixedFloor( x ) )
#define cf2_intToFixed( i )                                              \
          ( (CF2_Fixed)( (FT_UInt32)(i) << 16 ) )
#define FT_MIN( a, b )  ( (a) < (b) ? (a) : (b) )
#define FT_MAX( a, b )  ( (a) > (b) ? (a) : (b) )
#define cf2_doubleToFixed( f )                                           \
          ( (CF2_Fixed)( (f) * 65536.0 + 0.5 ) )
#define CF2_MIN_COUNTER  cf2_doubleToFixed( 0.5 )
#define FALSE  0
#define ADD_INT32( a, b )                               \
          (FT_Int32)( (FT_UInt32)(a) + (FT_UInt32)(b) )
#define TRUE   1
#define ft_memcpy   memcpy
#define FT_MEM_COPY( dest, source, count )              \
          ft_memcpy( dest, source, (FT_Offset)(count) )
#define SUB_INT32( a, b )                               \
          (FT_Int32)( (FT_UInt32)(a) - (FT_UInt32)(b) )
#define CF2_SET_ERROR( error, e )              \
          cf2_setError( error, FT_Err_##e )

enum
{
  CF2_PairBottom = 4,
  CF2_PairTop = 8,
  CF2_Locked = 0x10,
  CF2_MAX_HINT_EDGES = 0xc0,
  FT_Err_Stack_Overflow = 0x82
};

typedef unsigned __int64 size_t;
typedef signed int FT_Int32;
typedef unsigned int FT_UInt32;
typedef unsigned int FT_UFast;
typedef unsigned __int64 FT_UInt64;
typedef unsigned char FT_Bool;
typedef unsigned char FT_Byte;
typedef signed int FT_Int;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef int FT_Error;
typedef size_t FT_Offset;
typedef FT_Int32 CF2_F16Dot16;
typedef struct CF2_ArrStackRec_
{
  unsigned char  unk0x000[0x8]; /* 0x000 */
  FT_Error* error;              /* 0x008 */
  size_t sizeItem;              /* 0x010 */
  size_t allocated;             /* 0x018 */
  size_t chunk;                 /* 0x020 */
  size_t count;                 /* 0x028 */
  unsigned char  unk0x030[0x8]; /* 0x030 */
  void* ptr;                    /* 0x038 */
} CF2_ArrStackRec, *CF2_ArrStack;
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
  unsigned char  unk0x000[0x10];        /* 0x000 */
  CF2_ArrStack hintMoves;               /* 0x010 */
  unsigned char  unk0x018[0x4];         /* 0x018 */
  CF2_F16Dot16 scale;                   /* 0x01C */
  FT_UFast count;                       /* 0x020 */
  unsigned char  unk0x024[0x4];         /* 0x024 */
  CF2_HintRec edge[CF2_MAX_HINT_EDGES]; /* 0x028 */
} CF2_HintMapRec, *CF2_HintMap;
typedef struct CF2_HintMoveRec_
{
  size_t j;                     /* 0x000 */
  CF2_F16Dot16 moveUp;          /* 0x008 */
  unsigned char  unk0x00C[0x4]; /* 0x00C */
} CF2_HintMoveRec, *CF2_HintMove;

// cf2_arrstack_setNumElements
FT_Bool sub_00000001409F4F90(CF2_ArrStack arrstack, size_t numElements);   // 0x00000001409F4F90
// iblis: differs FreeType 2.9 declares it with these types; the ABI is the same

static void cf2_arrstack_clear(CF2_ArrStack arrstack)
{

  arrstack->count = 0;
}

static FT_Bool cf2_hint_isPair(const CF2_Hint hint)
{
  return (FT_Bool)( ( hint->flags                      &
                      ( CF2_PairBottom | CF2_PairTop ) ) != 0 );
}

static FT_Bool cf2_hint_isLocked(const CF2_Hint hint)
{
  return (FT_Bool)( ( hint->flags & CF2_Locked ) != 0 );
}

static void cf2_arrstack_push(CF2_ArrStack arrstack, const void* ptr)
{

  if ( arrstack->count == arrstack->allocated )
  {
    /* grow the buffer by one chunk */
    if ( !sub_00000001409F4F90(
           arrstack, arrstack->allocated + arrstack->chunk ) )
    {
      /* on error, ignore the push */
      return;
    }
  }

  {
    size_t  offset = arrstack->count * arrstack->sizeItem;
    void*   newPtr = (FT_Byte*)arrstack->ptr + offset;

    FT_MEM_COPY( newPtr, ptr, arrstack->sizeItem );
    arrstack->count += 1;
  }
}

static __forceinline FT_Long FT_DivFix(FT_Long a_, FT_Long b_)
{
    FT_Int s = 1;
    FT_UInt64 a, b, q;
    FT_Long q_;
    a = (FT_UInt64)a_;
    b = (FT_UInt64)b_;
    do { if ( a_ < 0 ) { a = 0U - (a); s = -s; } } while ( 0 );
    do { if ( b_ < 0 ) { b = 0U - (b); s = -s; } } while ( 0 );
    q = b > 0 ? ( ( a << 16 ) + ( b >> 1 ) ) / b
              : 0x7FFFFFFFUL;
    q_ = (FT_Long)q;
    return s < 0 ? (FT_Long)( (FT_ULong)0 - (FT_ULong)(q_) ) : q_;
  }

static size_t cf2_arrstack_size(const CF2_ArrStack arrstack)
{

  return arrstack->count;
}

static void cf2_setError(FT_Error* error, FT_Error value)
{
  if ( error && !*error )
    *error = value;
}

static void* cf2_arrstack_getPointer(const CF2_ArrStack arrstack, size_t idx)
{
  void*  newPtr;

  if ( idx >= arrstack->count )
  {
    /* overflow */
    CF2_SET_ERROR( arrstack->error, Stack_Overflow );
    idx = 0;    /* choose safe default */
  }

  newPtr = (FT_Byte*)arrstack->ptr + idx * arrstack->sizeItem;

  return newPtr;
}

// 0x00000001409F6C90
void sub_00000001409F6C90(CF2_HintMap hintmap)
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
        hintmap->edge[j - 1].dsCoord =
          ADD_INT32( hintmap->edge[j - 1].dsCoord, hintMove->moveUp );
      }
    }
  }
}
