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

// FreeType T1_Builder_FuncsRec (psaux.h)
struct __declspec(align(16)) T1_Builder_FuncsRec_FT
{
    void* init;                             // 0x00
    void* done;                             // 0x08
    void* check_points;                     // 0x10
    void* add_point;                        // 0x18
    void* add_point1;                       // 0x20
    void* add_contour;                      // 0x28
    void* start_point;                      // 0x30
    void* close_contour;                    // 0x38
};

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
    T1_Builder_FuncsRec_FT funcs;           // 0x70
};
typedef T1_BuilderRec_FT* T1_Builder;

// FreeType t1_builder_funcs (psobjs.c / psauxmod.c)
extern const T1_Builder_FuncsRec_FT g_000000014157E470;   // 0x000000014157E470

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

// FreeType t1_builder_init (psobjs.c)
// 0x00000001409806F0
void sub_00000001409806F0(T1_Builder builder, FT_Face face, FT_Size size, FT_GlyphSlot glyph, FT_Bool hinting)
{
    builder->parse_state = 0; /* T1_Parse_Start */
    builder->load_points = 1;

    builder->face = face;
    builder->glyph = glyph;
    builder->memory = face->memory;

    if (glyph)
    {
        FT_GlyphLoader loader = glyph->internal->loader;

        builder->loader = loader;
        builder->base = &loader->base.outline;
        builder->current = &loader->current.outline;
        FT_GlyphLoader_Rewind(loader);

        builder->hints_globals = size->internal->module_data;
        builder->hints_funcs = 0;

        if (hinting)
            builder->hints_funcs = glyph->internal->glyph_hints;
    }

    builder->pos_x = 0;
    builder->pos_y = 0;

    builder->left_bearing.x = 0;
    builder->left_bearing.y = 0;
    builder->advance.x = 0;
    builder->advance.y = 0;

    builder->funcs = g_000000014157E470;
}
