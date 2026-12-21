typedef int TCoord;
typedef long TPos;
typedef long TArea;

// FreeType gray_TWorker (ftgrays.c), only what this function uses
struct gray_TWorker_RL_FT
{
    char unk0x000[0x110];
    TCoord min_ey;                          // 0x110
    TCoord max_ey;                          // 0x114
    TArea area;                             // 0x118
    TCoord cover;                           // 0x11C
    char unk0x120[0x148 - 0x120];
    TPos x;                                 // 0x148
    TPos y;                                 // 0x14C
};
typedef gray_TWorker_RL_FT* gray_PWorker;
#define ras (*worker)

void sub_00000001409D9D50(gray_PWorker worker, TCoord ex, TCoord ey);   // 0x00000001409D9D50
// iblis: differs FreeType gray_set_cell, called with the rasterizer worker it belongs to

#define PIXEL_BITS 8
#define ONE_PIXEL (1 << PIXEL_BITS)
#define TRUNC(x) (TCoord)((x) >> PIXEL_BITS)
#define SUBPIXELS(x) ((TPos)(x) * ONE_PIXEL)
#define FT_UDIVPREP(c, b) long b##_r = c ? (long)(0xFFFFFFFFUL >> PIXEL_BITS) / (b) : 0
#define FT_UDIV(a, b) (TCoord)(((unsigned long)(a) * (unsigned long)(b##_r)) >> (sizeof(long) * 8 - PIXEL_BITS))

// FreeType gray_render_line (ftgrays.c)
// 0x00000001409D9E00
void sub_00000001409D9E00(gray_PWorker worker, TPos to_x, TPos to_y)
{
    TPos dx, dy, fx1, fy1, fx2, fy2;
    TCoord ex1, ex2, ey1, ey2;

    ey1 = TRUNC(ras.y);
    ey2 = TRUNC(to_y);

    if ((ey1 >= ras.max_ey && ey2 >= ras.max_ey) ||
        (ey1 < ras.min_ey && ey2 < ras.min_ey))
        goto End;

    ex1 = TRUNC(ras.x);
    ex2 = TRUNC(to_x);

    fx1 = ras.x - SUBPIXELS(ex1);
    fy1 = ras.y - SUBPIXELS(ey1);

    dx = to_x - ras.x;
    dy = to_y - ras.y;

    if (ex1 == ex2 && ey1 == ey2)
        ;
    else if (dy == 0)
    {
        sub_00000001409D9D50(worker, ex2, ey2);
        goto End;
    }
    else if (dx == 0)
    {
        if (dy > 0)
            do
            {
                fy2 = ONE_PIXEL;
                ras.cover += (fy2 - fy1);
                ras.area += (fy2 - fy1) * fx1 * 2;
                fy1 = 0;
                ey1++;
                sub_00000001409D9D50(worker, ex1, ey1);
            } while (ey1 != ey2);
        else
            do
            {
                fy2 = 0;
                ras.cover += (fy2 - fy1);
                ras.area += (fy2 - fy1) * fx1 * 2;
                fy1 = ONE_PIXEL;
                ey1--;
                sub_00000001409D9D50(worker, ex1, ey1);
            } while (ey1 != ey2);
    }
    else
    {
        TPos prod = dx * fy1 - dy * fx1;
        FT_UDIVPREP(ex1 != ex2, dx);
        FT_UDIVPREP(ey1 != ey2, dy);

        do
        {
            if (prod <= 0 &&
                prod - dx * ONE_PIXEL > 0)
            {
                fx2 = 0;
                fy2 = (TPos)FT_UDIV(-prod, -dx);
                prod -= dy * ONE_PIXEL;
                ras.cover += (fy2 - fy1);
                ras.area += (fy2 - fy1) * (fx1 + fx2);
                fx1 = ONE_PIXEL;
                fy1 = fy2;
                ex1--;
            }
            else if (prod - dx * ONE_PIXEL <= 0 &&
                     prod - dx * ONE_PIXEL + dy * ONE_PIXEL > 0)
            {
                prod -= dx * ONE_PIXEL;
                fx2 = (TPos)FT_UDIV(-prod, dy);
                fy2 = ONE_PIXEL;
                ras.cover += (fy2 - fy1);
                ras.area += (fy2 - fy1) * (fx1 + fx2);
                fx1 = fx2;
                fy1 = 0;
                ey1++;
            }
            else if (prod - dx * ONE_PIXEL + dy * ONE_PIXEL <= 0 &&
                     prod + dy * ONE_PIXEL >= 0)
            {
                prod += dy * ONE_PIXEL;
                fx2 = ONE_PIXEL;
                fy2 = (TPos)FT_UDIV(prod, dx);
                ras.cover += (fy2 - fy1);
                ras.area += (fy2 - fy1) * (fx1 + fx2);
                fx1 = 0;
                fy1 = fy2;
                ex1++;
            }
            else
            {
                fy2 = 0;
                fx2 = (TPos)FT_UDIV(prod, -dy);
                prod += dx * ONE_PIXEL;
                ras.cover += (fy2 - fy1);
                ras.area += (fy2 - fy1) * (fx1 + fx2);
                fx1 = fx2;
                fy1 = ONE_PIXEL;
                ey1--;
            }

            sub_00000001409D9D50(worker, ex1, ey1);
        } while (ex1 != ex2 || ey1 != ey2);
    }

    fx2 = to_x - SUBPIXELS(ex2);
    fy2 = to_y - SUBPIXELS(ey2);

    ras.cover += (fy2 - fy1);
    ras.area += (fy2 - fy1) * (fx1 + fx2);

End:
    ras.x = to_x;
    ras.y = to_y;
}
