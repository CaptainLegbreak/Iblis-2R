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
};
typedef CF2_GlyphPathRec_FT* CF2_GlyphPath;

// FreeType cf2_glyphpath_closeOpenPath (pshints.c)
void sub_0000000140985AC0(CF2_GlyphPath glyphpath);   // 0x0000000140985AC0
// iblis: differs FreeType cf2_glyphpath_closeOpenPath takes the glyph path
// FreeType cf2_hintmap_build (pshints.c)
void sub_00000001409845F0(CF2_HintMap hintmap, void* hStemHintArray, void* vStemHintArray, CF2_HintMask hintMask, CF2_Fixed hintOrigin, FT_Bool initialMap);   // 0x00000001409845F0
// FreeType cf2_glyphpath_hintPoint (pshints.c)
void sub_0000000140984D30(CF2_GlyphPath glyphpath, CF2_HintMap hintmap, FT_Vector_FT* ppt, CF2_Fixed x, CF2_Fixed y);   // 0x0000000140984D30
// iblis: differs FreeType cf2_glyphpath_hintPoint takes the glyph path, its hint map, the output point and 16.16 x, y

// FreeType cf2_hintmap_isValid (pshints.c)
static __forceinline FT_Bool cf2_hintmap_isValid(const CF2_HintMap hintmap)
{
    return hintmap->isValid;
}

// FreeType cf2_glyphpath_moveTo (pshints.c)
static __forceinline void cf2_glyphpath_moveTo(CF2_GlyphPath glyphpath, CF2_Fixed x, CF2_Fixed y)
{
    sub_0000000140985AC0(glyphpath);

    /* save the parameters of the move for later, when we'll know how to */
    /* offset it;                                                        */
    /* also save last move point                                         */
    glyphpath->currentCS.x = glyphpath->start.x = x;
    glyphpath->currentCS.y = glyphpath->start.y = y;

    glyphpath->moveIsPending = TRUE;

    /* ensure we have a valid map with current mask */
    if (!glyphpath->hintMap.isValid ||
        glyphpath->hintMask->isNew)
        sub_00000001409845F0(&glyphpath->hintMap,
                             glyphpath->hStemHintArray,
                             glyphpath->vStemHintArray,
                             glyphpath->hintMask,
                             glyphpath->hintOriginY,
                             FALSE);

    /* save a copy of current HintMap to use when drawing initial point */
    glyphpath->firstHintMap = glyphpath->hintMap; /* structure copy */
}

// FreeType cf2_glyphpath_pushMove (pshints.c)
// 0x0000000140985330
void sub_0000000140985330(CF2_GlyphPath glyphpath, FT_Vector_FT start)
{
    CF2_CallbackParamsRec_FT params;

    params.op = 1; /* CF2_PathOpMoveTo */
    params.pt0 = glyphpath->currentDS;

    /* Test if move has really happened yet; it would have called */
    /* `cf2_hintmap_build' to set `isValid'.                   */
    if (!cf2_hintmap_isValid(&glyphpath->hintMap))
    {
        /* we are in transition from first moveTo to first lineTo   */
        /* so build the hintMap with the hints in effect at moveTo  */
        cf2_glyphpath_moveTo(glyphpath,
                             glyphpath->start.x,
                             glyphpath->start.y);
    }

    sub_0000000140984D30(glyphpath,
                         &glyphpath->hintMap,
                         &params.pt1,
                         start.x,
                         start.y);

    /* note: pt2 and pt3 are unused */
    glyphpath->callbacks->moveTo(glyphpath->callbacks, &params);

    glyphpath->currentDS = params.pt1;
    glyphpath->offsetStart0 = start;
}
