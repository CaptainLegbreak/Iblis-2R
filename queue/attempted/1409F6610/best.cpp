#include "/home/claude/scripts/ft/psbuilder.h"
typedef int FT_Error;
#include "/home/claude/scripts/ft/cffbuilder.h"
typedef int CF2_Fixed;

// FreeType cff_builder_start_point (psobjs.c)
FT_Error sub_00000001409F3D50(CFF_Builder_FT* builder, FT_Pos x, FT_Pos y);   // 0x00000001409F3D50
// iblis: differs FreeType cff_builder_start_point takes the CFF builder and two FT_Pos coordinates

// FreeType CF2_CallbackParamsRec (psglue.h)
struct CF2_PointRec_FT
{
    CF2_Fixed x;                            // 0x00
    CF2_Fixed y;                            // 0x04
};
struct CF2_CallbackParamsRec_FT
{
    CF2_PointRec_FT pt0;                    // 0x00
    CF2_PointRec_FT pt1;                    // 0x08
    CF2_PointRec_FT pt2;                    // 0x10
    CF2_PointRec_FT pt3;                    // 0x18
    int op;                                 // 0x20
};
typedef const CF2_CallbackParamsRec_FT* CF2_CallbackParams;

// FreeType CF2_OutlineCallbacksRec (psglue.h), only error
struct CF2_OutlineCallbacksRec_FT
{
    FT_Byte pad_0[0x30];
    FT_Error* error;                        // 0x30
};
typedef CF2_OutlineCallbacksRec_FT* CF2_OutlineCallbacks;

// FreeType CFF_Decoder: builder first
struct CFF_Decoder_FT
{
    CFF_Builder_FT builder;                 // 0x00
};

// FreeType CF2_OutlineRec (psft.h)
struct CF2_OutlineRec_FT
{
    CF2_OutlineCallbacksRec_FT root;        // 0x00
    CFF_Decoder_FT* decoder;                // 0x38
};
typedef CF2_OutlineRec_FT* CF2_Outline;

// FreeType cff_builder_add_point (cffgload.c)
static __forceinline void cff_builder_add_point(CFF_Builder_FT* builder, FT_Pos x, FT_Pos y, FT_Byte flag)
{
    FT_Outline_FT* outline = builder->current;

    if (builder->load_points)
    {
        FT_Vector_FT* point = outline->points + outline->n_points;
        FT_Byte* control = (FT_Byte*)outline->tags + outline->n_points;

        point->x = x >> 10;
        point->y = y >> 10;
        *control = (FT_Byte)(flag ? 1 : 2);
    }
    outline->n_points++;
}

// FreeType cff_check_points (cffgload.c)
static __forceinline FT_Error cff_check_points(CFF_Builder_FT* builder, FT_Int count)
{
    return FT_GLYPHLOADER_CHECK_POINTS(builder->loader, count, 0);
}

// FreeType cf2_builder_cubeTo (cf2ft.c)
// 0x00000001409F6610
void sub_00000001409F6610(CF2_OutlineCallbacks callbacks, const CF2_CallbackParams params)
{
    FT_Error error;

    /* downcast the object pointer */
    CF2_Outline outline = (CF2_Outline)callbacks;
    CFF_Builder_FT* builder;

    builder = &outline->decoder->builder;

    if (!builder->path_begin)
    {
        /* record the move before the line; also check points and set */
        /* `path_begin'                                               */
        error = sub_00000001409F3D50(builder, params->pt0.x, params->pt0.y);
        if (error)
        {
            if (!*callbacks->error)
                *callbacks->error = error;
            return;
        }
    }

    /* prepare room for 3 points: 2 off-curve, 1 on-curve */
    error = cff_check_points(builder, 3);
    if (error)
    {
        if (!*callbacks->error)
            *callbacks->error = error;
        return;
    }

    cff_builder_add_point(builder, params->pt1.x, params->pt1.y, 0);
    cff_builder_add_point(builder, params->pt2.x, params->pt2.y, 0);
    cff_builder_add_point(builder, params->pt3.x, params->pt3.y, 1);
}
