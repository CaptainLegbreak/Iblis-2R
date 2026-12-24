typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef long FT_Pos;

// FreeType FT_Vector / FT_Outline (ftimage.h)
struct FT_Vector_FT
{
    FT_Pos x;                               // 0x00
    FT_Pos y;                               // 0x04
};
struct FT_Outline_FT
{
    short n_contours;                       // 0x00
    short n_points;                         // 0x02
    FT_Vector_FT* points;                   // 0x08
    char* tags;                             // 0x10
    short* contours;                        // 0x18
    int flags;                              // 0x20
};

// FreeType CFF_Builder / PS_Builder (only current and load_points)
struct CFF_Builder_FT
{
    FT_Byte pad_0[0x28];
    FT_Outline_FT* current;                 // 0x28
    FT_Byte pad_30[0x59 - 0x30];
    FT_Bool load_points;                    // 0x59
};

// FreeType cff_builder_add_point (psaux/psobjs.c)
// 0x0000000140980D10
void sub_0000000140980D10(CFF_Builder_FT* builder, FT_Pos x, FT_Pos y, FT_Byte flag)
{
    FT_Outline_FT* outline = builder->current;

    if (builder->load_points)
    {
        FT_Vector_FT* point = outline->points + outline->n_points;
        FT_Byte* control = (FT_Byte*)outline->tags + outline->n_points;

        /* cf2_decoder_parse_charstrings uses 16.16 coordinates */
        point->x = x >> 10;
        point->y = y >> 10;
        *control = (FT_Byte)(flag ? 1 : 2); /* FT_CURVE_TAG_ON : FT_CURVE_TAG_CUBIC */
    }
    outline->n_points++;
}
