#include "/home/claude/scripts/ft/psbuilder.h"
typedef int FT_Error;
#include "/home/claude/scripts/ft/cffbuilder.h"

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

// FreeType cff_builder_add_point1 (cffgload.c)
static __forceinline FT_Error cff_builder_add_point1(CFF_Builder_FT* builder, FT_Pos x, FT_Pos y)
{
    FT_Error error;

    error = FT_GLYPHLOADER_CHECK_POINTS(builder->loader, 1, 0);
    if (!error)
        cff_builder_add_point(builder, x, y, 1);

    return error;
}

// FreeType cff_builder_add_contour (cffgload.c)
static __forceinline FT_Error cff_builder_add_contour(CFF_Builder_FT* builder)
{
    FT_Outline_FT* outline = builder->current;
    FT_Error error;

    if (!builder->load_points)
    {
        outline->n_contours++;
        return 0;
    }

    error = FT_GLYPHLOADER_CHECK_POINTS(builder->loader, 0, 1);
    if (!error)
    {
        if (outline->n_contours > 0)
            outline->contours[outline->n_contours - 1] =
                (short)(outline->n_points - 1);

        outline->n_contours++;
    }

    return error;
}

// FreeType cff_builder_start_point (cffgload.c)
// 0x00000001409F3A80
FT_Error sub_00000001409F3A80(CFF_Builder_FT* builder, FT_Pos x, FT_Pos y)
{
    FT_Error error = 0;

    /* test whether we are building a new contour */
    if (!builder->path_begin)
    {
        builder->path_begin = 1;
        error = cff_builder_add_contour(builder);
        if (!error)
            error = cff_builder_add_point1(builder, x, y);
    }

    return error;
}
