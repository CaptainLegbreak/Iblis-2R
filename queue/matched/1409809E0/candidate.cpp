// FreeType outline, glyph loader, slot and size records for the PostScript builders (psobjs.c)
typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef short FT_Short;
typedef int FT_Int;
typedef unsigned int FT_UInt;
typedef long FT_Pos;
struct FT_MemoryRec_;
typedef FT_MemoryRec_* FT_Memory;

// FreeType FT_Vector / FT_BBox / FT_Outline (ftimage.h)
struct FT_Vector_FT
{
    FT_Pos x;                               // 0x00
    FT_Pos y;                               // 0x04
};
struct FT_BBox_FT
{
    FT_Pos xMin, yMin, xMax, yMax;          // 0x00
};
struct FT_Outline_FT
{
    FT_Short n_contours;                    // 0x00
    FT_Short n_points;                      // 0x02
    FT_Vector_FT* points;                   // 0x08
    char* tags;                             // 0x10
    FT_Short* contours;                     // 0x18
    FT_Int flags;                           // 0x20
};

// FreeType FT_GlyphLoadRec / FT_GlyphLoaderRec (ftgloadr.h)
struct FT_GlyphLoadRec_FT
{
    FT_Outline_FT outline;                  // 0x00
    FT_Vector_FT* extra_points;             // 0x28
    FT_Vector_FT* extra_points2;            // 0x30
    FT_UInt num_subglyphs;                  // 0x38
    void* subglyphs;                        // 0x40
};
typedef FT_GlyphLoadRec_FT* FT_GlyphLoad;
struct FT_GlyphLoaderRec_FT
{
    FT_Memory memory;                       // 0x00
    FT_UInt max_points;                     // 0x08
    FT_UInt max_contours;                   // 0x0C
    FT_UInt max_subglyphs;                  // 0x10
    FT_Bool use_extra;                      // 0x14
    FT_GlyphLoadRec_FT base;                // 0x18
    FT_GlyphLoadRec_FT current;             // 0x60
    void* other;                            // 0xA8
};
typedef FT_GlyphLoaderRec_FT* FT_GlyphLoader;

// FreeType FT_Slot_InternalRec (ftobjs.h)
struct FT_Slot_InternalRec_FT
{
    FT_GlyphLoader loader;                  // 0x00
    FT_UInt flags;                          // 0x08
    FT_Bool glyph_transformed;              // 0x0C
    FT_Byte glyph_matrix[0x10];             // 0x10
    FT_Vector_FT glyph_delta;               // 0x20
    void* glyph_hints;                      // 0x28
};

// FreeType FT_GlyphSlotRec (only internal)
struct FT_GlyphSlotRec_FT
{
    FT_Byte pad_0[0xF0];
    FT_Slot_InternalRec_FT* internal;       // 0xF0
};
typedef FT_GlyphSlotRec_FT* FT_GlyphSlot;

// FreeType FT_FaceRec (only memory)
struct FT_FaceRec_FT
{
    FT_Byte pad_0[0x98];
    FT_Memory memory;                       // 0x98
};
typedef FT_FaceRec_FT* FT_Face;

// FreeType FT_Size_InternalRec / FT_SizeRec (only internal)
struct FT_Size_InternalRec_FT
{
    void* module_data;                      // 0x00
};
struct FT_SizeRec_FT
{
    FT_Byte pad_0[0x38];
    FT_Size_InternalRec_FT* internal;       // 0x38
};
typedef FT_SizeRec_FT* FT_Size;

// FreeType builder funcs table: 8 function pointers, 16-byte aligned in .rdata
struct __declspec(align(16)) Builder_FuncsRec_FT
{
    void* funcs[8];                         // 0x00
};

// FreeType FT_GlyphLoader_Rewind (ftgloadr.c)
static __forceinline void FT_GlyphLoader_Rewind(FT_GlyphLoader loader)
{
    FT_GlyphLoad base = &loader->base;
    FT_GlyphLoad current = &loader->current;

    base->outline.n_points = 0;
    base->outline.n_contours = 0;
    base->num_subglyphs = 0;

    *current = *base;
}

typedef int FT_Error;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef long FT_Fixed;
// needs psbuilder.h first and FT_Error
// FreeType CFF_Builder (psaux.h / cffgload.h)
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
FT_Error sub_0000000140962F80(FT_GlyphLoader loader, FT_UInt n_points, FT_UInt n_contours);   // 0x0000000140962F80
// iblis: differs FreeType FT_GlyphLoader_CheckPoints takes the glyph loader and unsigned point and contour counts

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
     : sub_0000000140962F80((_loader), (FT_UInt)(_points), (FT_UInt)(_contours)))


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
// 0x00000001409809E0
FT_Error sub_00000001409809E0(T1_Builder builder, FT_Pos x, FT_Pos y)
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
