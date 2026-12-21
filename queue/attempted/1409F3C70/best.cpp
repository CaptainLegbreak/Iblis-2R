#include "/home/claude/scripts/ft/psbuilder.h"
typedef int FT_Error;
#include "/home/claude/scripts/ft/cffbuilder.h"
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
extern const PS_Builder_FuncsRec_FT g_0000000141660620;   // 0x0000000141660620

// FreeType ps_builder_init (psobjs.c)
// 0x00000001409F3C70
void sub_00000001409F3C70(PS_Builder_FT* ps_builder, void* builder, FT_Bool is_t1)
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

    ps_builder->funcs = g_0000000141660620;
    ps_builder->is_t1 = is_t1;
}
