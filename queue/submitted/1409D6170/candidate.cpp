// FreeType FT_Outline (ftimage.h)
struct FT_Vector_GL_FT
{
    long x;                                 // 0x00
    long y;                                 // 0x04
};
struct FT_Outline_GL_FT
{
    short n_contours;                       // 0x00
    short n_points;                         // 0x02
    FT_Vector_GL_FT* points;                // 0x08
    char* tags;                             // 0x10
    short* contours;                        // 0x18
    int flags;                              // 0x20
};

// FreeType FT_SubGlyphRec
struct FT_SubGlyphRec_GL_FT
{
    char unk0x00[0x20];
};

// FreeType FT_GlyphLoadRec
struct FT_GlyphLoadRec_GL_FT
{
    FT_Outline_GL_FT outline;               // 0x00
    FT_Vector_GL_FT* extra_points;          // 0x28
    FT_Vector_GL_FT* extra_points2;         // 0x30
    unsigned int num_subglyphs;             // 0x38
    FT_SubGlyphRec_GL_FT* subglyphs;        // 0x40
};

// FreeType FT_GlyphLoaderRec
struct FT_GlyphLoaderRec_GL_FT
{
    void* memory;                           // 0x00
    unsigned int max_points;                // 0x08
    unsigned int max_contours;              // 0x0C
    unsigned int max_subglyphs;             // 0x10
    unsigned char use_extra;                // 0x14
    FT_GlyphLoadRec_GL_FT base;             // 0x18
    FT_GlyphLoadRec_GL_FT current;          // 0x60
};
typedef FT_GlyphLoaderRec_GL_FT* FT_GlyphLoader_GL;

#define FT_OFFSET(base, count) ((base) + (count))

// FreeType FT_GlyphLoader_Adjust_Points (ftgloadr.c)
static void FT_GlyphLoader_Adjust_Points(FT_GlyphLoader_GL loader)
{
    FT_Outline_GL_FT* base = &loader->base.outline;
    FT_Outline_GL_FT* current = &loader->current.outline;

    current->points = FT_OFFSET(base->points, base->n_points);
    current->tags = FT_OFFSET(base->tags, base->n_points);
    current->contours = FT_OFFSET(base->contours, base->n_contours);

    /* handle extra points table - if any */
    if (loader->use_extra)
    {
        loader->current.extra_points = loader->base.extra_points + base->n_points;
        loader->current.extra_points2 = loader->base.extra_points2 + base->n_points;
    }
}

// FreeType FT_GlyphLoader_Adjust_Subglyphs (ftgloadr.c)
static void FT_GlyphLoader_Adjust_Subglyphs(FT_GlyphLoader_GL loader)
{
    FT_GlyphLoadRec_GL_FT* base = &loader->base;
    FT_GlyphLoadRec_GL_FT* current = &loader->current;

    current->subglyphs = FT_OFFSET(base->subglyphs, base->num_subglyphs);
}

// FreeType FT_GlyphLoader_Prepare (ftgloadr.c)
// 0x00000001409D6170
void sub_00000001409D6170(FT_GlyphLoader_GL loader)
{
    FT_GlyphLoadRec_GL_FT* current = &loader->current;

    current->outline.n_points = 0;
    current->outline.n_contours = 0;
    current->num_subglyphs = 0;

    FT_GlyphLoader_Adjust_Points(loader);
    FT_GlyphLoader_Adjust_Subglyphs(loader);
}
