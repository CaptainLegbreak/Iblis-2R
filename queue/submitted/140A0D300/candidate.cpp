// FreeType Current_Ratio (ttinterp.c): the current aspect ratio scaling factor along the projection vector, cached
// in tt_metrics.ratio.
typedef int FT_Int;
typedef int FT_Int32;
typedef unsigned int FT_UInt32;
typedef long FT_Long;
typedef long FT_Fixed;
typedef long FT_Pos;
typedef long FT_F26Dot6;
typedef short FT_F2Dot14;

FT_Fixed sub_00000001409D5720(FT_Pos x, FT_Pos y);   // 0x00000001409D5720

// FreeType TT_ExecContextRec (ttinterp.h), the fields used here.
struct TT_ExecContextRec_140A0D300
{
    char pad000[0x198];
    FT_Long x_ratio;                        // 0x198  tt_metrics.x_ratio
    FT_Long y_ratio;                        // 0x19C  tt_metrics.y_ratio
    char pad1A0[0x04];
    FT_Long ratio;                          // 0x1A4  tt_metrics.ratio
    char pad1A8[0x22];
    FT_F2Dot14 projVector_x;                // 0x1CA  GS.projVector.x
    FT_F2Dot14 projVector_y;                // 0x1CC  GS.projVector.y
};

// FreeType TT_MulFix14 (ttinterp.c, the portable 32-bit version)
static __forceinline FT_Int32 TT_MulFix14(FT_Int32 a, FT_Int b)
{
    FT_Int32 sign;
    FT_UInt32 ah, al, mid, lo, hi;

    sign = a ^ b;

    if (a < 0)
        a = -a;
    if (b < 0)
        b = -b;

    ah = (FT_UInt32)((a >> 16) & 0xFFFFU);
    al = (FT_UInt32)(a & 0xFFFFU);

    lo = al * b;
    mid = ah * b;
    hi = mid >> 16;
    mid = (mid << 16) + (1 << 13); /* rounding */
    lo += mid;
    if (lo < mid)
        hi += 1;

    mid = (lo >> 14) | (hi << 18);

    return sign >= 0 ? (FT_Int32)mid : -(FT_Int32)mid;
}

// 0x0000000140A0D300
FT_Long sub_0000000140A0D300(TT_ExecContextRec_140A0D300* exc)
{
    if (!exc->ratio)
    {
        if (exc->projVector_y == 0)
            exc->ratio = exc->x_ratio;

        else if (exc->projVector_x == 0)
            exc->ratio = exc->y_ratio;

        else
        {
            FT_Pos x, y;

            x = TT_MulFix14(exc->x_ratio, exc->projVector_x);
            y = TT_MulFix14(exc->y_ratio, exc->projVector_y);
            exc->ratio = sub_00000001409D5720(x, y);
        }
    }
    return exc->ratio;
}
