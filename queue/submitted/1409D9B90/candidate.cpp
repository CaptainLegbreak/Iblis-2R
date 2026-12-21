typedef int FT_Int;
typedef long FT_Fixed;
typedef long FT_Pos;
typedef FT_Fixed FT_Angle;

// FreeType FT_Vector
struct FT_Vector_FT
{
    FT_Pos x;
    FT_Pos y;
};
typedef FT_Vector_FT FT_Vector;

#define FT_ANGLE_PI (180L << 16)
#define FT_ANGLE_PI2 (FT_ANGLE_PI / 2)
#define FT_TRIG_MAX_ITERS 23
#define FT_PAD_FLOOR(x, n) ((x) & ~((n) - 1))
#define FT_PAD_ROUND(x, n) FT_PAD_FLOOR((x) + ((n) / 2), n)

// ft_trig_arctan_table
extern const FT_Angle g_000000014165DEE0[];   // 0x000000014165DEE0

// FreeType ft_trig_pseudo_polarize (fttrigon.c)
// 0x00000001409D9B90
void sub_00000001409D9B90(FT_Vector* vec)
{
    FT_Angle theta;
    FT_Int i;
    FT_Fixed x, y, xtemp, b;
    const FT_Angle* arctanptr;

    x = vec->x;
    y = vec->y;

    if (y > x)
    {
        if (y > -x)
        {
            theta = FT_ANGLE_PI2;
            xtemp = y;
            y = -x;
            x = xtemp;
        }
        else
        {
            theta = y > 0 ? FT_ANGLE_PI : -FT_ANGLE_PI;
            x = -x;
            y = -y;
        }
    }
    else
    {
        if (y < -x)
        {
            theta = -FT_ANGLE_PI2;
            xtemp = -y;
            y = x;
            x = xtemp;
        }
        else
        {
            theta = 0;
        }
    }

    arctanptr = g_000000014165DEE0;

    for (i = 1, b = 1; i < FT_TRIG_MAX_ITERS; b <<= 1, i++)
    {
        if (y > 0)
        {
            xtemp = x + ((y + b) >> i);
            y = y - ((x + b) >> i);
            x = xtemp;
            theta += *arctanptr++;
        }
        else
        {
            xtemp = x - ((y + b) >> i);
            y = y + ((x + b) >> i);
            x = xtemp;
            theta -= *arctanptr++;
        }
    }

    if (theta >= 0)
        theta = FT_PAD_ROUND(theta, 16);
    else
        theta = -FT_PAD_ROUND(-theta, 16);

    vec->x = x;
    vec->y = theta;
}
