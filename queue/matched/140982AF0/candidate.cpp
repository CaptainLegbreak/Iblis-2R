typedef unsigned char FT_Bool;
typedef int FT_Int32;
typedef unsigned int FT_UInt32;
typedef int CF2_Fixed;
typedef unsigned int CF2_UInt;
#define TRUE 1
#define FALSE 0

#define ADD_INT32(a, b) (FT_Int32)((FT_UInt32)(a) + (FT_UInt32)(b))
#define SUB_INT32(a, b) (FT_Int32)((FT_UInt32)(a) - (FT_UInt32)(b))
#define FT_MIN(a, b) ((a) < (b) ? (a) : (b))
#define FT_MAX(a, b) ((a) > (b) ? (a) : (b))
#define cf2_intToFixed(i) ((CF2_Fixed)((FT_UInt32)(i) << 16))
#define cf2_fixedRound(x) ((CF2_Fixed)(((FT_UInt32)(x) + 0x8000U) & 0xFFFF0000UL))

// FreeType CF2_HintRec (pshints.h)
struct CF2_HintRec_FT
{
    CF2_UInt flags;                         // 0x00
    size_t index;                           // 0x08
    CF2_Fixed csCoord;                      // 0x10
    CF2_Fixed dsCoord;                      // 0x14
    CF2_Fixed scale;                        // 0x18
};
typedef CF2_HintRec_FT* CF2_Hint;

enum
{
    CF2_PairBottom = 0x01,
    CF2_PairTop = 0x02,
    CF2_GhostBottom = 0x04,
    CF2_GhostTop = 0x08,
    CF2_Locked = 0x10
};

static __forceinline FT_Bool cf2_hint_isValid(const CF2_Hint hint)
{
    return (FT_Bool)(hint->flags != 0);
}
static __forceinline FT_Bool cf2_hint_isTop(const CF2_Hint hint)
{
    return (FT_Bool)((hint->flags & (CF2_PairTop | CF2_GhostTop)) != 0);
}
static __forceinline FT_Bool cf2_hint_isBottom(const CF2_Hint hint)
{
    return (FT_Bool)((hint->flags & (CF2_PairBottom | CF2_GhostBottom)) != 0);
}
static __forceinline void cf2_hint_lock(CF2_Hint hint)
{
    hint->flags |= CF2_Locked;
}

// FreeType CF2_BlueRec (psblues.h)
struct CF2_BlueRec_FT
{
    CF2_Fixed csBottomEdge;                 // 0x00
    CF2_Fixed csTopEdge;                    // 0x04
    CF2_Fixed csFlatEdge;                   // 0x08
    CF2_Fixed dsFlatEdge;                   // 0x0C
    FT_Bool bottomZone;                     // 0x10
};

// FreeType CF2_BluesRec (psblues.h)
struct CF2_BluesRec_FT
{
    CF2_Fixed scale;                        // 0x00
    CF2_UInt count;                         // 0x04
    FT_Bool suppressOvershoot;              // 0x08
    FT_Bool doEmBoxHints;                   // 0x09
    CF2_Fixed blueScale;                    // 0x0C
    CF2_Fixed blueShift;                    // 0x10
    CF2_Fixed blueFuzz;                     // 0x14
    CF2_Fixed boost;                        // 0x18
    CF2_HintRec_FT emBoxTopEdge;            // 0x20
    CF2_HintRec_FT emBoxBottomEdge;         // 0x40
    CF2_BlueRec_FT zone[12];                // 0x60
};
typedef const CF2_BluesRec_FT* CF2_Blues;

// FreeType cf2_blues_capture (psblues.c)
// 0x0000000140982AF0
FT_Bool sub_0000000140982AF0(const CF2_Blues blues, CF2_Hint bottomHintEdge, CF2_Hint topHintEdge)
{
    /* TODO: validate? */
    CF2_Fixed csFuzz = blues->blueFuzz;

    /* new position of captured edge */
    CF2_Fixed dsNew;

    /* amount that hint is moved when positioned */
    CF2_Fixed dsMove = 0;

    FT_Bool captured = FALSE;
    CF2_UInt i;

    /* TODO: search once without blue fuzz for compatibility with coretype? */
    for (i = 0; i < blues->count; i++)
    {
        if (blues->zone[i].bottomZone &&
            cf2_hint_isBottom(bottomHintEdge))
        {
            if (SUB_INT32(blues->zone[i].csBottomEdge, csFuzz) <=
                    bottomHintEdge->csCoord &&
                bottomHintEdge->csCoord <=
                    ADD_INT32(blues->zone[i].csTopEdge, csFuzz))
            {
                /* bottom edge captured by bottom zone */

                if (blues->suppressOvershoot)
                    dsNew = blues->zone[i].dsFlatEdge;

                else if (SUB_INT32(blues->zone[i].csTopEdge,
                                   bottomHintEdge->csCoord) >=
                         blues->blueShift)
                {
                    /* guarantee minimum of 1 pixel overshoot */
                    dsNew = FT_MIN(
                        cf2_fixedRound(bottomHintEdge->dsCoord),
                        SUB_INT32(blues->zone[i].dsFlatEdge,
                                  cf2_intToFixed(1)));
                }

                else
                {
                    /* simply round captured edge */
                    dsNew = cf2_fixedRound(bottomHintEdge->dsCoord);
                }

                dsMove = SUB_INT32(dsNew, bottomHintEdge->dsCoord);
                captured = TRUE;

                break;
            }
        }

        if (!blues->zone[i].bottomZone && cf2_hint_isTop(topHintEdge))
        {
            if (SUB_INT32(blues->zone[i].csBottomEdge, csFuzz) <=
                    topHintEdge->csCoord &&
                topHintEdge->csCoord <=
                    ADD_INT32(blues->zone[i].csTopEdge, csFuzz))
            {
                /* top edge captured by top zone */

                if (blues->suppressOvershoot)
                    dsNew = blues->zone[i].dsFlatEdge;

                else if (SUB_INT32(topHintEdge->csCoord,
                                   blues->zone[i].csBottomEdge) >=
                         blues->blueShift)
                {
                    /* guarantee minimum of 1 pixel overshoot */
                    dsNew = FT_MAX(
                        cf2_fixedRound(topHintEdge->dsCoord),
                        ADD_INT32(blues->zone[i].dsFlatEdge,
                                  cf2_intToFixed(1)));
                }

                else
                {
                    /* simply round captured edge */
                    dsNew = cf2_fixedRound(topHintEdge->dsCoord);
                }

                dsMove = SUB_INT32(dsNew, topHintEdge->dsCoord);
                captured = TRUE;

                break;
            }
        }
    }

    if (captured)
    {
        /* move both edges and flag them `locked' */
        if (cf2_hint_isValid(bottomHintEdge))
        {
            bottomHintEdge->dsCoord = ADD_INT32(bottomHintEdge->dsCoord,
                                                dsMove);
            cf2_hint_lock(bottomHintEdge);
        }

        if (cf2_hint_isValid(topHintEdge))
        {
            topHintEdge->dsCoord = ADD_INT32(topHintEdge->dsCoord, dsMove);
            cf2_hint_lock(topHintEdge);
        }
    }

    return captured;
}
