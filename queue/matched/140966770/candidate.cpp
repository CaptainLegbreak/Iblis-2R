// FreeType (src/base/ftoutln.c): FT_Vector_Transform, with FT_MulFix (ftcalc.c, 64-bit path) inlined.
typedef long FT_Long;
typedef long FT_Fixed;
typedef long FT_Pos;
typedef long long FT_Int64;

struct FT_Vector_140966770
{
    FT_Pos x;
    FT_Pos y;
};

struct FT_Matrix_140966770
{
    FT_Fixed xx, xy;
    FT_Fixed yx, yy;
};

static inline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{
    FT_Int64 ab = (FT_Int64)a_ * (FT_Int64)b_;
    return (FT_Long)((ab + 0x8000L - (ab < 0)) >> 16);
}

// 0x140966770
void sub_0000000140966770(FT_Vector_140966770* vector, const FT_Matrix_140966770* matrix)
{
    FT_Pos xz, yz;

    if (!vector || !matrix)
        return;

    xz = FT_MulFix(vector->x, matrix->xx) + FT_MulFix(vector->y, matrix->xy);
    yz = FT_MulFix(vector->x, matrix->yx) + FT_MulFix(vector->y, matrix->yy);

    vector->x = xz;
    vector->y = yz;
}
