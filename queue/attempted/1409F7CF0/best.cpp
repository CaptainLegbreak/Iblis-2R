typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef int FT_Int32;
typedef long FT_Pos;
typedef int CF2_Fixed;
#define TRUE 1
#define FALSE 0
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

// FreeType FT_Vector (ftimage.h)
struct FT_Vector_FT
{
    FT_Pos x;                               // 0x00
    FT_Pos y;                               // 0x04
};

// FreeType CF2_CallbackParamsRec (psglue.h)
struct CF2_CallbackParamsRec_FT
{
    FT_Vector_FT pt0;                       // 0x00
    FT_Vector_FT pt1;                       // 0x08
    FT_Vector_FT pt2;                       // 0x10
    FT_Vector_FT pt3;                       // 0x18
    int op;                                 // 0x20
};
typedef CF2_CallbackParamsRec_FT* CF2_CallbackParams;

struct CF2_OutlineCallbacksRec_FT;
typedef CF2_OutlineCallbacksRec_FT* CF2_OutlineCallbacks;
typedef void (*CF2_Callback_Type2)(CF2_OutlineCallbacks callbacks, const CF2_CallbackParams params);

// FreeType CF2_OutlineCallbacksRec (psglue.h)
struct CF2_OutlineCallbacksRec_FT
{
    CF2_Callback_Type2 moveTo;              // 0x00
    CF2_Callback_Type2 lineTo;              // 0x08
    CF2_Callback_Type2 quadTo;              // 0x10
    CF2_Callback_Type2 cubeTo;              // 0x18
};

// FreeType CF2_HintMapRec (pshints.h), only isValid
struct CF2_HintMapRec_FT
{
    FT_Byte pad_0[0x18];
    FT_Bool isValid;                        // 0x18
    FT_Byte pad_19[0x1828 - 0x19];
};
typedef CF2_HintMapRec_FT* CF2_HintMap;

// FreeType CF2_HintMaskRec (pshints.h)
struct CF2_HintMaskRec_FT
{
    FT_Int32* error;                        // 0x00
    FT_Bool isValid;                        // 0x08
    FT_Bool isNew;                          // 0x09
};
typedef CF2_HintMaskRec_FT* CF2_HintMask;

// FreeType CF2_GlyphPathRec (pshints.h), the fields used here
struct CF2_GlyphPathRec_FT
{
    void* font;                             // 0x00
    CF2_OutlineCallbacks callbacks;         // 0x08
    CF2_HintMapRec_FT hintMap;              // 0x10
    CF2_HintMapRec_FT firstHintMap;         // 0x1838
    FT_Byte pad_3060[0x48DF - 0x3060];
    FT_Bool moveIsPending;                  // 0x48DF
    void* hStemHintArray;                   // 0x48E0
    void* vStemHintArray;                   // 0x48E8
    CF2_HintMask hintMask;                  // 0x48F0
    CF2_Fixed hintOriginY;                  // 0x48F8
    FT_Byte pad_48FC[0x4918 - 0x48FC];
    FT_Vector_FT offsetStart0;              // 0x4918
    FT_Vector_FT offsetStart1;              // 0x4920
    FT_Vector_FT currentCS;                 // 0x4928
    FT_Vector_FT currentDS;                 // 0x4930
    FT_Vector_FT start;                     // 0x4938
    FT_Bool pathIsOpen;                     // 0x4940
    FT_Bool pathIsClosing;                  // 0x4941
    FT_Bool darken;                         // 0x4942
    FT_Bool moveIsPending2;                 // 0x4943
    int prevElemOp;                         // 0x4944
    FT_Vector_FT prevElemP0;                // 0x4948
    FT_Vector_FT prevElemP1;                // 0x4950
    FT_Vector_FT prevElemP2;                // 0x4958
    FT_Vector_FT prevElemP3;                // 0x4960
};
typedef CF2_GlyphPathRec_FT* CF2_GlyphPath;

// FreeType cf2_glyphpath_hintPoint (pshints.c)
void sub_00000001409F7940(CF2_GlyphPath glyphpath, CF2_HintMap hintmap, FT_Vector_FT* ppt, CF2_Fixed x, CF2_Fixed y);   // 0x00000001409F7940
// iblis: differs FreeType cf2_glyphpath_hintPoint takes the glyph path, its hint map, the output point and 16.16 x, y
// FreeType cf2_glyphpath_computeIntersection (pshints.c)
FT_Bool sub_00000001409F7A50(CF2_GlyphPath glyphpath, const FT_Vector_FT* u1, const FT_Vector_FT* u2, const FT_Vector_FT* v1, const FT_Vector_FT* v2, FT_Vector_FT* intersection);   // 0x00000001409F7A50

enum
{
    CF2_PathOpMoveTo = 1,
    CF2_PathOpLineTo = 2,
    CF2_PathOpQuadTo = 3,
    CF2_PathOpCubeTo = 4
};

// FreeType cf2_glyphpath_pushPrevElem (pshints.c)
// 0x00000001409F7CF0
void sub_00000001409F7CF0(CF2_GlyphPath glyphpath, CF2_HintMap hintmap, FT_Vector_FT* nextP0, FT_Vector_FT nextP1, FT_Bool close)
{
    CF2_CallbackParamsRec_FT params;

    FT_Vector_FT* prevP0;
    FT_Vector_FT* prevP1;

    FT_Vector_FT intersection = { 0, 0 };
    FT_Bool useIntersection = FALSE;

    if (glyphpath->prevElemOp == CF2_PathOpLineTo)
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
    if (prevP1->x != nextP0->x || prevP1->y != nextP0->y)
    {
        /* previous element does not join next element:             */
        /* adjust end point of previous element to the intersection */
        useIntersection = sub_00000001409F7A50(glyphpath,
                                               prevP0,
                                               prevP1,
                                               nextP0,
                                               &nextP1,
                                               &intersection);
        if (useIntersection)
        {
            /* modify the last point of the cached element (either line or */
            /* curve)                                                      */
            *prevP1 = intersection;
        }
    }

    params.pt0 = glyphpath->currentDS;

    switch (glyphpath->prevElemOp)
    {
    case CF2_PathOpLineTo:
        params.op = CF2_PathOpLineTo;

        /* note: pt2 and pt3 are unused */

        if (close)
        {
            /* use first hint map if closing */
            sub_00000001409F7940(glyphpath,
                                 &glyphpath->firstHintMap,
                                 &params.pt1,
                                 glyphpath->prevElemP1.x,
                                 glyphpath->prevElemP1.y);
        }
        else
        {
            sub_00000001409F7940(glyphpath,
                                 hintmap,
                                 &params.pt1,
                                 glyphpath->prevElemP1.x,
                                 glyphpath->prevElemP1.y);
        }

        /* output only non-zero length lines */
        if (params.pt0.x != params.pt1.x || params.pt0.y != params.pt1.y)
        {
            glyphpath->callbacks->lineTo(glyphpath->callbacks, &params);

            glyphpath->currentDS = params.pt1;
        }
        break;

    case CF2_PathOpCubeTo:
        params.op = CF2_PathOpCubeTo;

        /* TODO: should we intersect the interior joins (p1-p2 and p2-p3)? */
        sub_00000001409F7940(glyphpath,
                             hintmap,
                             &params.pt1,
                             glyphpath->prevElemP1.x,
                             glyphpath->prevElemP1.y);
        sub_00000001409F7940(glyphpath,
                             hintmap,
                             &params.pt2,
                             glyphpath->prevElemP2.x,
                             glyphpath->prevElemP2.y);
        sub_00000001409F7940(glyphpath,
                             hintmap,
                             &params.pt3,
                             glyphpath->prevElemP3.x,
                             glyphpath->prevElemP3.y);

        glyphpath->callbacks->cubeTo(glyphpath->callbacks, &params);

        glyphpath->currentDS = params.pt3;

        break;
    }

    if (!useIntersection || close)
    {
        /* insert connecting line between end of previous element and start */
        /* of next one                                                      */
        /* note: this is usually a zero-length line                         */
        params.op = CF2_PathOpLineTo;

        sub_00000001409F7940(glyphpath,
                             close ? &glyphpath->firstHintMap : hintmap,
                             &params.pt1,
                             nextP0->x,
                             nextP0->y);

        params.pt0 = glyphpath->currentDS;

        if (params.pt0.x != params.pt1.x || params.pt0.y != params.pt1.y)
        {
            glyphpath->callbacks->lineTo(glyphpath->callbacks, &params);

            glyphpath->currentDS = params.pt1;
        }
    }

    if (useIntersection)
    {
        /* return intersection point to caller */
        *nextP0 = intersection;
    }
}
