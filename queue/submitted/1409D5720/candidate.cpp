typedef int FT_Int;
typedef unsigned int FT_UInt32;
typedef long FT_Fixed;
typedef long FT_Pos;
typedef unsigned long FT_ULong;
typedef unsigned long long FT_UInt64;

// FreeType FT_Vector
struct FT_Vector_FT
{
    FT_Pos x;
    FT_Pos y;
};
typedef FT_Vector_FT FT_Vector;

#define FT_ABS(a) ((a) < 0 ? -(a) : (a))
#define FT_TRIG_SCALE 0xDBD95B16UL

FT_Int sub_00000001409D9AB0(FT_Vector* vec);   // 0x00000001409D9AB0
void sub_00000001409D9B90(FT_Vector* vec);   // 0x00000001409D9B90

// FreeType ft_trig_downscale (fttrigon.c, 64-bit path)
static __forceinline FT_Fixed ft_trig_downscale(FT_Fixed val)
{
    FT_Int s = 1;
    FT_UInt64 v;

    if (val < 0)
    {
        val = -val;
        s = -1;
    }

    v = (FT_UInt64)val * FT_TRIG_SCALE + 0x40000000UL;
    val = (FT_Fixed)(v >> 32);

    return s < 0 ? -val : val;
}

// FreeType FT_Vector_Length (fttrigon.c). The whole-program optimizer passes the vector's two
// coordinates in registers in place of the pointer.
// 0x00000001409D5720
FT_Fixed sub_00000001409D5720(FT_Pos x, FT_Pos y)
{
    FT_Int shift;
    FT_Vector v;

    // LTCG passed the vector as one packed 64-bit value; rebuilding it that way keeps its 64-bit copy
    *(unsigned long long*)&v = ((unsigned long long)(FT_ULong)y << 32) | (FT_ULong)x;

    if (v.x == 0)
    {
        return FT_ABS(v.y);
    }
    else if (v.y == 0)
    {
        return FT_ABS(v.x);
    }

    shift = sub_00000001409D9AB0(&v);
    sub_00000001409D9B90(&v);

    v.x = ft_trig_downscale(v.x);

    if (shift > 0)
        return (v.x + (1L << (shift - 1))) >> shift;

    return (FT_Fixed)((FT_UInt32)v.x << -shift);
}
