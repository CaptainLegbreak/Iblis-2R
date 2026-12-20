// FreeType (src/base/ftcalc.c): FT_Vector_NormLen, with the portable FT_MSB inlined. Normalizes the vector to unit
// length in 16.16 and returns its original length.
typedef long FT_Pos;
typedef int FT_Int;
typedef int FT_Int32;
typedef unsigned int FT_UInt32;

struct FT_Vector_1409D5880
{
    FT_Pos x;
    FT_Pos y;
};

#define FT_MOVE_SIGN(x, x_unsigned, s)     \
    do                                     \
    {                                      \
        if (x < 0)                         \
        {                                  \
            x_unsigned = 0U - (x_unsigned); \
            s = -s;                        \
        }                                  \
    } while (0)

static inline FT_Int FT_MSB(FT_UInt32 z)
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

// 0x00000001409D5880
FT_UInt32 sub_00000001409D5880(FT_Vector_1409D5880* vector)
{
    FT_Int32 x_ = vector->x;
    FT_Int32 y_ = vector->y;
    FT_Int32 b, z;
    FT_UInt32 x, y, u, v, l;
    FT_Int sx = 1, sy = 1, shift;

    x = (FT_UInt32)x_;
    y = (FT_UInt32)y_;

    FT_MOVE_SIGN(x_, x, sx);
    FT_MOVE_SIGN(y_, y, sy);

    if (x == 0)
    {
        if (y > 0)
            vector->y = sy * 0x10000;
        return y;
    }
    else if (y == 0)
    {
        if (x > 0)
            vector->x = sx * 0x10000;
        return x;
    }

    l = x > y ? x + (y >> 1) : y + (x >> 1);

    shift = 31 - FT_MSB(l);
    shift -= 15 + (l >= (0xAAAAAAAAUL >> shift));

    if (shift > 0)
    {
        x <<= shift;
        y <<= shift;

        l = x > y ? x + (y >> 1) : y + (x >> 1);
    }
    else
    {
        x >>= -shift;
        y >>= -shift;
        l >>= -shift;
    }

    b = 0x10000 - (FT_Int32)l;

    x_ = (FT_Int32)x;
    y_ = (FT_Int32)y;

    do
    {
        u = (FT_UInt32)(x_ + (x_ * b >> 16));
        v = (FT_UInt32)(y_ + (y_ * b >> 16));

        z = -(FT_Int32)(u * u + v * v) / 0x200;
        z = z * ((0x10000 + b) >> 8) / 0x10000;

        b += z;

    } while (z > 0);

    vector->x = sx < 0 ? -(FT_Pos)u : (FT_Pos)u;
    vector->y = sy < 0 ? -(FT_Pos)v : (FT_Pos)v;

    l = (FT_UInt32)(0x10000 + (FT_Int32)(u * x + v * y) / 0x10000);
    if (shift > 0)
        l = (l + (1 << (shift - 1))) >> shift;
    else
        l <<= -shift;

    return l;
}
