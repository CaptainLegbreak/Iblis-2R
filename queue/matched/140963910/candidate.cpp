// iblis: lang:c
/* FreeType 2.8.1, src/base/ftobjs.c: presets the bitmap metrics of a glyph slot from its outline. FT_Outline_Get_CBox
   (src/base/ftoutln.c) and ft_lcd_padding (src/base/ftlcdfil.c, without FT_CONFIG_OPTION_SUBPIXEL_RENDERING) are
   inlined. */
typedef signed long FT_Pos;
typedef unsigned long FT_ULong;
typedef int FT_Int;

typedef struct FT_Vector_
{
    FT_Pos x;                               /* 0x00 */
    FT_Pos y;                               /* 0x04 */
} FT_Vector;

typedef struct FT_BBox_
{
    FT_Pos xMin, yMin;                      /* 0x00 */
    FT_Pos xMax, yMax;                      /* 0x08 */
} FT_BBox;

typedef enum FT_Pixel_Mode_
{
    FT_PIXEL_MODE_NONE = 0,
    FT_PIXEL_MODE_MONO,
    FT_PIXEL_MODE_GRAY,
    FT_PIXEL_MODE_GRAY2,
    FT_PIXEL_MODE_GRAY4,
    FT_PIXEL_MODE_LCD,
    FT_PIXEL_MODE_LCD_V,
    FT_PIXEL_MODE_BGRA
} FT_Pixel_Mode;

typedef enum FT_Render_Mode_
{
    FT_RENDER_MODE_NORMAL = 0,
    FT_RENDER_MODE_LIGHT,
    FT_RENDER_MODE_MONO,
    FT_RENDER_MODE_LCD,
    FT_RENDER_MODE_LCD_V
} FT_Render_Mode;

typedef struct FT_Bitmap_
{
    unsigned int rows;                      /* 0x00 */
    unsigned int width;                     /* 0x04 */
    int pitch;                              /* 0x08 */
    unsigned char* buffer;                  /* 0x10 */
    unsigned short num_grays;               /* 0x18 */
    unsigned char pixel_mode;               /* 0x1A */
    unsigned char palette_mode;             /* 0x1B */
    void* palette;                          /* 0x20 */
} FT_Bitmap;

typedef struct FT_Outline_
{
    short n_contours;                       /* 0x00 */
    short n_points;                         /* 0x02 */
    FT_Vector* points;                      /* 0x08 */
    char* tags;                             /* 0x10 */
    short* contours;                        /* 0x18 */
    int flags;                              /* 0x20 */
} FT_Outline;

typedef struct FT_Slot_InternalRec_
{
    void* loader;                           /* 0x00 */
    unsigned int flags;                     /* 0x08 */
} FT_Slot_InternalRec;

typedef struct FT_GlyphSlotRec_
{
    char unk0x0[0x68];
    FT_Bitmap bitmap;                       /* 0x68 */
    FT_Int bitmap_left;                     /* 0x90 */
    FT_Int bitmap_top;                      /* 0x94 */
    FT_Outline outline;                     /* 0x98 */
    char unk0xC0[0x30];
    FT_Slot_InternalRec* internal;          /* 0xF0 */
} FT_GlyphSlotRec, *FT_GlyphSlot;

#define FT_GLYPH_OWN_BITMAP 0x1U
#define ADD_LONG(a, b) (FT_Pos)((FT_ULong)(a) + (FT_ULong)(b))
#define FT_PAD_FLOOR(x, n) ((x) & ~((n) - 1))
#define FT_PAD_ROUND_LONG(x, n) FT_PAD_FLOOR(ADD_LONG((x), (n) / 2), n)
#define FT_PAD_CEIL(x, n) FT_PAD_FLOOR((x) + ((n) - 1), n)
#define FT_PAD_CEIL_LONG(x, n) FT_PAD_FLOOR(ADD_LONG((x), (n) - 1), n)
#define FT_PIX_FLOOR(x) ((x) & ~63)
#define FT_PIX_ROUND_LONG(x) FT_PIX_FLOOR(ADD_LONG((x), 32))
#define FT_PIX_CEIL_LONG(x) FT_PIX_FLOOR(ADD_LONG((x), 63))

static void FT_Outline_Get_CBox(const FT_Outline* outline, FT_BBox* acbox)
{
    FT_Pos xMin, yMin, xMax, yMax;

    if (outline && acbox)
    {
        if (outline->n_points == 0)
        {
            xMin = 0;
            yMin = 0;
            xMax = 0;
            yMax = 0;
        }
        else
        {
            FT_Vector* vec = outline->points;
            FT_Vector* limit = vec + outline->n_points;

            xMin = xMax = vec->x;
            yMin = yMax = vec->y;
            vec++;

            for (; vec < limit; vec++)
            {
                FT_Pos x, y;

                x = vec->x;
                if (x < xMin)
                    xMin = x;
                if (x > xMax)
                    xMax = x;

                y = vec->y;
                if (y < yMin)
                    yMin = y;
                if (y > yMax)
                    yMax = y;
            }
        }
        acbox->xMin = xMin;
        acbox->xMax = xMax;
        acbox->yMin = yMin;
        acbox->yMax = yMax;
    }
}

static void ft_lcd_padding(FT_Pos* Min, FT_Pos* Max, FT_GlyphSlot slot)
{
    (void)slot;
    *Min -= 21;
    *Max += 21;
}

// 0x0000000140963910
void sub_0000000140963910(FT_GlyphSlot slot, FT_Render_Mode mode, const FT_Vector* origin)
{
    FT_Outline* outline = &slot->outline;
    FT_Bitmap* bitmap = &slot->bitmap;

    FT_Pixel_Mode pixel_mode;

    FT_BBox cbox;
    FT_Pos x_shift = 0;
    FT_Pos y_shift = 0;
    FT_Pos x_left, y_top;
    FT_Pos width, height, pitch;

    if (slot->internal && (slot->internal->flags & FT_GLYPH_OWN_BITMAP))
        return;

    if (origin)
    {
        x_shift = origin->x;
        y_shift = origin->y;
    }

    /* compute the control box, and grid-fit it, */
    /* taking into account the sub-pixel shift   */
    FT_Outline_Get_CBox(outline, &cbox);

    cbox.xMin += x_shift;
    cbox.yMin += y_shift;
    cbox.xMax += x_shift;
    cbox.yMax += y_shift;

    switch (mode)
    {
    case FT_RENDER_MODE_MONO:
        pixel_mode = FT_PIXEL_MODE_MONO;
        /* undocumented but confirmed: bbox values get rounded    */
        /* unless the rounded box can collapse for a narrow glyph */
        if (cbox.xMax - cbox.xMin < 64)
        {
            cbox.xMin = FT_PIX_FLOOR(cbox.xMin);
            cbox.xMax = FT_PIX_CEIL_LONG(cbox.xMax);
        }
        else
        {
            cbox.xMin = FT_PIX_ROUND_LONG(cbox.xMin);
            cbox.xMax = FT_PIX_ROUND_LONG(cbox.xMax);
        }

        if (cbox.yMax - cbox.yMin < 64)
        {
            cbox.yMin = FT_PIX_FLOOR(cbox.yMin);
            cbox.yMax = FT_PIX_CEIL_LONG(cbox.yMax);
        }
        else
        {
            cbox.yMin = FT_PIX_ROUND_LONG(cbox.yMin);
            cbox.yMax = FT_PIX_ROUND_LONG(cbox.yMax);
        }
        break;

    case FT_RENDER_MODE_LCD:
        pixel_mode = FT_PIXEL_MODE_LCD;
        ft_lcd_padding(&cbox.xMin, &cbox.xMax, slot);
        goto Adjust;

    case FT_RENDER_MODE_LCD_V:
        pixel_mode = FT_PIXEL_MODE_LCD_V;
        ft_lcd_padding(&cbox.yMin, &cbox.yMax, slot);
        goto Adjust;

    case FT_RENDER_MODE_NORMAL:
    case FT_RENDER_MODE_LIGHT:
    default:
        pixel_mode = FT_PIXEL_MODE_GRAY;
    Adjust:
        cbox.xMin = FT_PIX_FLOOR(cbox.xMin);
        cbox.yMin = FT_PIX_FLOOR(cbox.yMin);
        cbox.xMax = FT_PIX_CEIL_LONG(cbox.xMax);
        cbox.yMax = FT_PIX_CEIL_LONG(cbox.yMax);
    }

    x_left = cbox.xMin >> 6;
    y_top = cbox.yMax >> 6;

    width = (FT_ULong)(cbox.xMax - cbox.xMin) >> 6;
    height = (FT_ULong)(cbox.yMax - cbox.yMin) >> 6;

    switch (pixel_mode)
    {
    case FT_PIXEL_MODE_MONO:
        pitch = ((width + 15) >> 4) << 1;
        break;

    case FT_PIXEL_MODE_LCD:
        width *= 3;
        pitch = FT_PAD_CEIL(width, 4);
        break;

    case FT_PIXEL_MODE_LCD_V:
        height *= 3;
        /* fall through */

    case FT_PIXEL_MODE_GRAY:
    default:
        pitch = width;
    }

    slot->bitmap_left = (FT_Int)x_left;
    slot->bitmap_top = (FT_Int)y_top;

    bitmap->pixel_mode = (unsigned char)pixel_mode;
    bitmap->num_grays = 256;
    bitmap->width = (unsigned int)width;
    bitmap->rows = (unsigned int)height;
    bitmap->pitch = pitch;
}
