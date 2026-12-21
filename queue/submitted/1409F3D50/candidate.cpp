#include "/home/claude/scripts/ft/psbuilder.h"
typedef int FT_Error;

// FreeType CFF_Builder (psaux.h)
struct CFF_Builder_FT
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
    FT_Bool path_begin;                     // 0x58
    FT_Bool load_points;                    // 0x59
    FT_Bool no_recurse;                     // 0x5A
    FT_Bool metrics_only;                   // 0x5B
    void* hints_funcs;                      // 0x60
    void* hints_globals;                    // 0x68
    Builder_FuncsRec_FT funcs;              // 0x70
};

// FreeType FT_GlyphLoader_CheckPoints (ftgloadr.c)
FT_Error sub_00000001409D5B90(FT_GlyphLoader loader, FT_UInt n_points, FT_UInt n_contours);   // 0x00000001409D5B90
// iblis: differs FreeType FT_GlyphLoader_CheckPoints takes the glyph loader and unsigned point and contour counts

// FreeType cff_builder_add_point1 (psobjs.c)
struct Builder_00000001409F3970;
int sub_00000001409F3970(Builder_00000001409F3970* pBuilder, int x, int y);   // 0x00000001409F3970

#define FT_GLYPHLOADER_CHECK_P(_loader, _count) \
    ((_count) == 0 || \
     ((FT_UInt)(_loader)->base.outline.n_points + \
      (FT_UInt)(_loader)->current.outline.n_points + \
      (FT_UInt)(_count)) <= (_loader)->max_points)

#define FT_GLYPHLOADER_CHECK_C(_loader, _count) \
    ((_count) == 0 || \
     ((FT_UInt)(_loader)->base.outline.n_contours + \
      (FT_UInt)(_loader)->current.outline.n_contours + \
      (FT_UInt)(_count)) <= (_loader)->max_contours)

#define FT_GLYPHLOADER_CHECK_POINTS(_loader, _points, _contours) \
    ((FT_GLYPHLOADER_CHECK_P(_loader, _points) && \
      FT_GLYPHLOADER_CHECK_C(_loader, _contours)) \
     ? 0 \
     : sub_00000001409D5B90((_loader), (FT_UInt)(_points), (FT_UInt)(_contours)))

// FreeType cff_builder_add_contour (psobjs.c)
static __forceinline FT_Error cff_builder_add_contour(CFF_Builder_FT* builder)
{
    FT_Outline_FT* outline = builder->current;
    FT_Error error;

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

// FreeType cff_builder_start_point (psobjs.c)
// 0x00000001409F3D50
FT_Error sub_00000001409F3D50(CFF_Builder_FT* builder, FT_Pos x, FT_Pos y)
{
    FT_Error error = 0;

    /* test whether we are building a new contour */
    if (!builder->path_begin)
    {
        builder->path_begin = 1;
        error = cff_builder_add_contour(builder);
        if (!error)
            error = sub_00000001409F3970((Builder_00000001409F3970*)builder, x, y);
    }

    return error;
}
