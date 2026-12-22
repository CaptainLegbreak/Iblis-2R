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
// 0x00000001409F6B90
static __declspec(noinline) CF2_Fixed sub_00000001409F6B90(CF2_HintMap hintmap, CF2_Fixed csCoord)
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

// 0x00000001409F6FF0
void sub_00000001409F6FF0(CF2_HintMap hintmap, CF2_Hint bottomHintEdge, CF2_Hint topHintEdge)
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
                   sub_00000001409F6B90(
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
      firstHintEdge->dsCoord = sub_00000001409F6B90( hintmap->initialHintMap,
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
