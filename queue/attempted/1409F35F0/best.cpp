#include "/home/claude/scripts/ft/psbuilder.h"
typedef int FT_Error;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef long FT_Fixed;
#include "/home/claude/scripts/ft/cffbuilder.h"

#define ADD_LONG(a, b) (FT_Long)((FT_ULong)(a) + (FT_ULong)(b))
// FreeType FT_RoundFix (ftcalc.c), inlined
static __forceinline FT_Fixed FT_RoundFix(FT_Fixed a)
{
    return (ADD_LONG(a, 0x8000L - (a < 0))) & ~0xFFFFL;
}
#define FIXED_TO_INT(x) (FT_RoundFix(x) >> 16)

// FreeType T1_BuilderRec (psaux.h)
struct T1_BuilderRec_FT
{
    FT_Memory memory;                       // 0x00
    FT_Face face;                           // 0x08
    FT_GlyphSlot glyph;                     // 0x10
    FT_GlyphLoader loader;                  // 0x18
    FT_Outline_FT* base;                    // 0x20
    FT_Outline_FT* current;                 // 0x28
    FT_Pos pos_x;                           // 0x30
    FT_Pos pos_y;                           // 0x34
    FT_Vector_FT left_bearing;              // 0x38
    FT_Vector_FT advance;                   // 0x40
    FT_BBox_FT bbox;                        // 0x48
    int parse_state;                        // 0x58
    FT_Bool load_points;                    // 0x5C
    FT_Bool no_recurse;                     // 0x5D
    FT_Bool metrics_only;                   // 0x5E
    void* hints_funcs;                      // 0x60
    void* hints_globals;                    // 0x68
    Builder_FuncsRec_FT funcs;              // 0x70
};
typedef T1_BuilderRec_FT* T1_Builder;

// FreeType t1_builder_add_point (psobjs.c)
static __forceinline void t1_builder_add_point(T1_Builder builder, FT_Pos x, FT_Pos y, FT_Byte flag)
{
    FT_Outline_FT* outline = builder->current;

    if (builder->load_points)
    {
        FT_Vector_FT* point = outline->points + outline->n_points;
        FT_Byte* control = (FT_Byte*)outline->tags + outline->n_points;

        point->x = FIXED_TO_INT(x);
        point->y = FIXED_TO_INT(y);
        *control = (FT_Byte)(flag ? 1 : 2); /* FT_CURVE_TAG_ON : FT_CURVE_TAG_CUBIC */
    }
    outline->n_points++;
}

// FreeType t1_builder_add_point1 (psobjs.c)
static __forceinline FT_Error t1_builder_add_point1(T1_Builder builder, FT_Pos x, FT_Pos y)
{
    FT_Error error;

    error = FT_GLYPHLOADER_CHECK_POINTS(builder->loader, 1, 0);
    if (!error)
        t1_builder_add_point(builder, x, y, 1);

    return error;
}

// FreeType t1_builder_add_contour (psobjs.c)
static __forceinline FT_Error t1_builder_add_contour(T1_Builder builder)
{
    FT_Outline_FT* outline = builder->current;
    FT_Error error;

    /* this might happen in invalid fonts */
    if (!outline)
        return 3; /* Invalid_File_Format */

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

// FreeType t1_builder_start_point (psobjs.c)
// 0x00000001409F35F0
FT_Error sub_00000001409F35F0(T1_Builder builder, FT_Pos x, FT_Pos y)
{
    FT_Error error = 3; /* Invalid_File_Format */

    /* test whether we are building a new contour */

    if (builder->parse_state == 3) /* T1_Parse_Have_Path */
        error = 0;
    else
    {
        builder->parse_state = 3;
        error = t1_builder_add_contour(builder);
        if (!error)
            error = t1_builder_add_point1(builder, x, y);
    }

    return error;
}
