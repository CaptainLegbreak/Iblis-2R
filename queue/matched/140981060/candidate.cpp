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

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
#define FT_MEM_ZERO(dest, count) memset(dest, 0, (unsigned long long)(count))
#define FT_ZERO(p) FT_MEM_ZERO(p, sizeof(*(p)))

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

// FreeType PS_Builder_FuncsRec (psaux.h)
struct PS_Builder_FuncsRec_FT
{
    void* init;                             // 0x00
    void* done;                             // 0x08
};

// FreeType PS_Builder (psaux.h)
struct PS_Builder_FT
{
    FT_Memory memory;                       // 0x00
    FT_Face face;                           // 0x08
    FT_GlyphSlot glyph;                     // 0x10
    FT_GlyphLoader loader;                  // 0x18
    FT_Outline_FT* base;                    // 0x20
    FT_Outline_FT* current;                 // 0x28
    FT_Pos* pos_x;                          // 0x30
    FT_Pos* pos_y;                          // 0x38
    FT_Vector_FT* left_bearing;             // 0x40
    FT_Vector_FT* advance;                  // 0x48
    FT_BBox_FT* bbox;                       // 0x50
    FT_Bool path_begin;                     // 0x58
    FT_Bool load_points;                    // 0x59
    FT_Bool no_recurse;                     // 0x5A
    FT_Bool metrics_only;                   // 0x5B
    FT_Bool is_t1;                          // 0x5C
    PS_Builder_FuncsRec_FT funcs;           // 0x60
};

// FreeType ps_builder_funcs (psauxmod.c)
extern const PS_Builder_FuncsRec_FT g_000000014157E840;   // 0x000000014157E840

// FreeType ps_builder_init (psobjs.c)
// 0x0000000140981060
void sub_0000000140981060(PS_Builder_FT* ps_builder, void* builder, FT_Bool is_t1)
{
    FT_ZERO(ps_builder);

    if (is_t1)
    {
        T1_Builder t1builder = (T1_Builder)builder;

        ps_builder->memory = t1builder->memory;
        ps_builder->face = (FT_Face)t1builder->face;
        ps_builder->glyph = (FT_GlyphSlot)t1builder->glyph;
        ps_builder->loader = t1builder->loader;
        ps_builder->base = t1builder->base;
        ps_builder->current = t1builder->current;

        ps_builder->pos_x = &t1builder->pos_x;
        ps_builder->pos_y = &t1builder->pos_y;

        ps_builder->left_bearing = &t1builder->left_bearing;
        ps_builder->advance = &t1builder->advance;

        ps_builder->bbox = &t1builder->bbox;
        ps_builder->path_begin = 0;
        ps_builder->load_points = t1builder->load_points;
        ps_builder->no_recurse = t1builder->no_recurse;

        ps_builder->metrics_only = t1builder->metrics_only;
    }
    else
    {
        CFF_Builder_FT* cffbuilder = (CFF_Builder_FT*)builder;

        ps_builder->memory = cffbuilder->memory;
        ps_builder->face = (FT_Face)cffbuilder->face;
        ps_builder->glyph = cffbuilder->glyph;
        ps_builder->loader = cffbuilder->loader;
        ps_builder->base = cffbuilder->base;
        ps_builder->current = cffbuilder->current;

        ps_builder->pos_x = &cffbuilder->pos_x;
        ps_builder->pos_y = &cffbuilder->pos_y;

        ps_builder->left_bearing = &cffbuilder->left_bearing;
        ps_builder->advance = &cffbuilder->advance;

        ps_builder->bbox = &cffbuilder->bbox;
        ps_builder->path_begin = cffbuilder->path_begin;
        ps_builder->load_points = cffbuilder->load_points;
        ps_builder->no_recurse = cffbuilder->no_recurse;

        ps_builder->metrics_only = cffbuilder->metrics_only;
    }

    ps_builder->funcs = g_000000014157E840;
    ps_builder->is_t1 = is_t1;
}
