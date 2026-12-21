#include "/home/claude/scripts/ft/cf2hint.h"
typedef unsigned char FT_Byte;
typedef long FT_Long;
typedef long long FT_Int64;

#define CF2_MAX_HINT_EDGES 192

// FreeType CF2_HintMapRec (pshints.h)
struct CF2_HintMapRec_FT
{
    void* font;                             // 0x00
    CF2_HintMapRec_FT* initialHintMap;      // 0x08
    void* hintMoves;                        // 0x10
    FT_Bool isValid;                        // 0x18
    FT_Bool hinted;                         // 0x19
    CF2_Fixed scale;                        // 0x1C
    CF2_UInt count;                         // 0x20
    CF2_UInt lastIndex;                     // 0x24
    CF2_HintRec_FT edge[CF2_MAX_HINT_EDGES]; // 0x28
};
typedef CF2_HintMapRec_FT* CF2_HintMap;

// FreeType cf2_hintmap_map (pshints.c)
CF2_Fixed sub_00000001409F6B90(CF2_HintMap hintmap, CF2_Fixed csCoord);   // 0x00000001409F6B90
// iblis: differs FreeType cf2_hintmap_map takes the hint map and a 16.16 character-space coordinate

// FreeType cf2_hintmap_isValid (pshints.c)
static __forceinline FT_Bool cf2_hintmap_isValid(const CF2_HintMap hintmap)
{
    return hintmap->isValid;
}

// FreeType FT_MulFix (ftcalc.c, 64-bit path), inlined
static __forceinline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{
    FT_Int64 ab = (FT_Int64)a_ * (FT_Int64)b_;

    /* this requires arithmetic right shift of signed numbers */
    return (FT_Long)((ab + 0x8000L - (ab < 0)) >> 16);
}

// FreeType cf2_hintmap_insertHint (pshints.c)
// 0x00000001409F6FF0
void sub_00000001409F6FF0(CF2_HintMap hintmap, CF2_Hint bottomHintEdge, CF2_Hint topHintEdge)
{
    CF2_UInt indexInsert;

    /* set default values, then check for edge hints */
    FT_Bool isPair = TRUE;
    CF2_Hint firstHintEdge = bottomHintEdge;
    CF2_Hint secondHintEdge = topHintEdge;

    /* determine how many and which edges to insert */
    if (!cf2_hint_isValid(bottomHintEdge))
    {
        /* insert only the top edge */
        firstHintEdge = topHintEdge;
        isPair = FALSE;
    }
    else if (!cf2_hint_isValid(topHintEdge))
    {
        /* insert only the bottom edge */
        isPair = FALSE;
    }

    /* paired edges must be in proper order */
    if (isPair &&
        topHintEdge->csCoord < bottomHintEdge->csCoord)
        return;

    /* linear search to find index value of insertion point */
    indexInsert = 0;
    for (; indexInsert < hintmap->count; indexInsert++)
    {
        if (hintmap->edge[indexInsert].csCoord >=
            firstHintEdge->csCoord)
            break;
    }

    if (indexInsert < hintmap->count)
    {
        /* we are inserting before an existing edge:    */
        /* verify that an existing edge is not the same */
        if (hintmap->edge[indexInsert].csCoord == firstHintEdge->csCoord)
            return; /* ignore overlapping stem hint */

        /* verify that a new pair does not straddle the next edge */
        if (isPair &&
            hintmap->edge[indexInsert].csCoord <= secondHintEdge->csCoord)
            return; /* ignore overlapping stem hint */

        /* verify that we are not inserting between paired edges */
        if (cf2_hint_isPairTop(&hintmap->edge[indexInsert]))
            return; /* ignore overlapping stem hint */
    }

    /* recompute device space locations using initial hint map */
    if (cf2_hintmap_isValid(hintmap->initialHintMap) &&
        !cf2_hint_isLocked(firstHintEdge))
    {
        if (isPair)
        {
            /* Use hint map to position the center of stem, and nominal scale */
            /* to position the two edges.  This preserves the stem width.     */
            CF2_Fixed midpoint =
                sub_00000001409F6B90(
                    hintmap->initialHintMap,
                    ADD_INT32(
                        secondHintEdge->csCoord,
                        firstHintEdge->csCoord) / 2);
            CF2_Fixed halfWidth =
                FT_MulFix(
                    SUB_INT32(secondHintEdge->csCoord,
                              firstHintEdge->csCoord) / 2,
                    hintmap->scale);

            firstHintEdge->dsCoord = SUB_INT32(midpoint, halfWidth);
            secondHintEdge->dsCoord = ADD_INT32(midpoint, halfWidth);
        }
        else
            firstHintEdge->dsCoord = sub_00000001409F6B90(hintmap->initialHintMap,
                                                          firstHintEdge->csCoord);
    }

    /*
     * Discard any hints that overlap in device space; this can occur
     * because locked hints have been moved to align with blue zones.
     */
    if (indexInsert > 0)
    {
        /* we are inserting after an existing edge */
        if (firstHintEdge->dsCoord < hintmap->edge[indexInsert - 1].dsCoord)
            return;
    }

    if (indexInsert < hintmap->count)
    {
        /* we are inserting before an existing edge */
        if (isPair)
        {
            if (secondHintEdge->dsCoord > hintmap->edge[indexInsert].dsCoord)
                return;
        }
        else
        {
            if (firstHintEdge->dsCoord > hintmap->edge[indexInsert].dsCoord)
                return;
        }
    }

    /* make room to insert */
    {
        CF2_UInt iSrc = hintmap->count - 1;
        CF2_UInt iDst = isPair ? hintmap->count + 1 : hintmap->count;

        CF2_UInt count = hintmap->count - indexInsert;

        if (iDst >= CF2_MAX_HINT_EDGES)
        {
            return;
        }

        while (count--)
            hintmap->edge[iDst--] = hintmap->edge[iSrc--];

        /* insert first edge */
        hintmap->edge[indexInsert] = *firstHintEdge; /* copy struct */
        hintmap->count += 1;

        if (isPair)
        {
            /* insert second edge */
            hintmap->edge[indexInsert + 1] = *secondHintEdge; /* copy struct */
            hintmap->count += 1;
        }
    }

    return;
}
