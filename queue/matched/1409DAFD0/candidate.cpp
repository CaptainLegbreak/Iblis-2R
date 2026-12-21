typedef unsigned short FT_UShort;
typedef short FT_Short;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef long FT_Fixed;
typedef long FT_Pos;
typedef int FT_Error;

struct FT_Vector_1409D9380
{
    FT_Pos x;
    FT_Pos y;
};
struct FT_Matrix_1409D9380
{
    FT_Fixed xx, xy;
    FT_Fixed yx, yy;
};
typedef FT_Vector_1409D9380 FT_Vector;
typedef FT_Matrix_1409D9380 FT_Matrix;

void sub_00000001409D9380(FT_Vector_1409D9380* vector, const FT_Matrix_1409D9380* matrix);   // 0x00000001409D9380

// FreeType FT_Outline
struct FT_Outline_FT
{
    FT_Short n_contours;                    // 0x00
    FT_Short n_points;                      // 0x02
    FT_Vector* points;                      // 0x08
    char* tags;                             // 0x10
    FT_Short* contours;                     // 0x18
    int flags;                              // 0x20
};
// FreeType FT_GlyphSlotRec, only format and outline
struct FT_GlyphSlotRec_Ol_FT
{
    char unk0x00[0x60];
    int format;                             // 0x60
    char unk0x64[0x98 - 0x64];
    FT_Outline_FT outline;                  // 0x98
};
// FreeType FT_RendererRec, up to glyph_format
struct FT_RendererRec_FT
{
    char unk0x00[0x20];
    int glyph_format;                       // 0x20
};

#define ADD_LONG(a, b) (FT_Long)((FT_ULong)(a) + (FT_ULong)(b))

// FreeType FT_Outline_Transform (ftoutln.c)
static inline void FT_Outline_Transform(const FT_Outline_FT* outline, const FT_Matrix* matrix)
{
    FT_Vector* vec;
    FT_Vector* limit;

    if (!outline || !matrix)
        return;

    vec = outline->points;
    limit = vec + outline->n_points;

    for (; vec < limit; vec++)
        sub_00000001409D9380(vec, matrix);
}
// FreeType FT_Outline_Translate (ftoutln.c)
static inline void FT_Outline_Translate(const FT_Outline_FT* outline, FT_Pos xOffset, FT_Pos yOffset)
{
    FT_UShort n;
    FT_Vector* vec;

    if (!outline)
        return;

    vec = outline->points;

    for (n = 0; n < outline->n_points; n++)
    {
        vec->x = ADD_LONG(vec->x, xOffset);
        vec->y = ADD_LONG(vec->y, yOffset);
        vec++;
    }
}

// FreeType ft_smooth_transform (ftsmooth.c)
// 0x00000001409DAFD0
FT_Error sub_00000001409DAFD0(FT_RendererRec_FT* render, FT_GlyphSlotRec_Ol_FT* slot, const FT_Matrix* matrix, const FT_Vector* delta)
{
    FT_Error error = 0;

    if (slot->format != render->glyph_format)
    {
        error = 6;
        goto Exit;
    }

    if (matrix)
        FT_Outline_Transform(&slot->outline, matrix);

    if (delta)
        FT_Outline_Translate(&slot->outline, delta->x, delta->y);

Exit:
    return error;
}
