typedef int FT_Int;
typedef unsigned int FT_UInt32;
typedef long FT_Pos;
typedef unsigned long FT_ULong;

// FreeType FT_Vector
struct FT_Vector_FT
{
    FT_Pos x;
    FT_Pos y;
};
typedef FT_Vector_FT FT_Vector;

#define FT_ABS(a) ((a) < 0 ? -(a) : (a))
#define FT_TRIG_SAFE_MSB 29

// FreeType FT_MSB (ftcalc.c, portable version)
static __forceinline FT_Int FT_MSB(FT_UInt32 z)
{
    FT_Int shift = 0;

    if (z & 0xFFFF0000UL)
    {
        z >>= 16;
        shift += 16;
    }
    if (z & 0x0000FF00UL)
    {
        z >>= 8;
        shift += 8;
    }
    if (z & 0x000000F0UL)
    {
        z >>= 4;
        shift += 4;
    }
    if (z & 0x0000000CUL)
    {
        z >>= 2;
        shift += 2;
    }
    if (z & 0x00000002UL)
    {
        shift += 1;
    }

    return shift;
}

// FreeType ft_trig_prenorm (fttrigon.c)
// 0x00000001409D9AB0
FT_Int sub_00000001409D9AB0(FT_Vector* vec)
{
    FT_Pos x, y;
    FT_Int shift;

    x = vec->x;
    y = vec->y;

    shift = FT_MSB((FT_UInt32)(FT_ABS(x) | FT_ABS(y)));

    if (shift <= FT_TRIG_SAFE_MSB)
    {
        shift = FT_TRIG_SAFE_MSB - shift;
        vec->x = (FT_Pos)((FT_ULong)x << shift);
        vec->y = (FT_Pos)((FT_ULong)y << shift);
    }
    else
    {
        shift -= FT_TRIG_SAFE_MSB;
        vec->x = x >> shift;
        vec->y = y >> shift;
        shift = -shift;
    }

    return shift;
}
