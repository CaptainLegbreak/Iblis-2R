// FreeType 2.10 psaux/cf2hints.c: cf2_glyphpath_computeOffset (stem darkening offset for one path element).
typedef int FT_Int32;
typedef unsigned int FT_UInt32;
typedef long FT_Long;
typedef long long FT_Int64;
typedef unsigned char FT_Bool;
typedef FT_Int32 CF2_Fixed;
typedef CF2_Fixed CF2_F16Dot16;

#define ADD_INT32(a, b) (FT_Int32)((FT_UInt32)(a) + (FT_UInt32)(b))
#define SUB_INT32(a, b) (FT_Int32)((FT_UInt32)(a) - (FT_UInt32)(b))
#define MUL_INT32(a, b) (FT_Int32)((FT_UInt32)(a) * (FT_UInt32)(b))
#define NEG_INT32(a) (FT_Int32)((FT_UInt32)0 - (FT_UInt32)(a))
#define cf2_doubleToFixed(f) ((CF2_Fixed)((f) * 65536.0 + 0.5))

static __forceinline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{
    FT_Int64 ab = (FT_Int64)a_ * (FT_Int64)b_;
    return (FT_Long)((ab + 0x8000L - (ab < 0)) >> 16);
}

struct CF2_FontRec_1409F8080
{
    char pad000[0x134];
    FT_Bool reverseWinding;                 // 0x134
};
struct CF2_OutlineCallbacksRec_1409F8080
{
    char pad00[0x20];
    CF2_Fixed windingMomentum;              // 0x20
};
struct CF2_GlyphPathRec_1409F8080
{
    CF2_FontRec_1409F8080* font;            // 0x0000
    CF2_OutlineCallbacksRec_1409F8080* callbacks;   // 0x0008
    char pad0010[0x48DE - 0x10];
    FT_Bool darken;                         // 0x48DE
    char pad48DF[0x4908 - 0x48DF];
    CF2_Fixed xOffset;                      // 0x4908
    CF2_Fixed yOffset;                      // 0x490C
};
typedef CF2_GlyphPathRec_1409F8080* CF2_GlyphPath;

static __forceinline CF2_Fixed cf2_getWindingMomentum(CF2_Fixed x1, CF2_Fixed y1, CF2_Fixed x2, CF2_Fixed y2)
{
    return (x1 >> 16) * (SUB_INT32(y2, y1) >> 16) - (y1 >> 16) * (SUB_INT32(x2, x1) >> 16);
}

// 0x00000001409F8080
void sub_00000001409F8080(CF2_GlyphPath glyphpath, CF2_Fixed x1, CF2_Fixed y1, CF2_Fixed x2, CF2_Fixed y2, CF2_Fixed* x, CF2_Fixed* y)
{
    CF2_Fixed dx = SUB_INT32(x2, x1);
    CF2_Fixed dy = SUB_INT32(y2, y1);

    if (glyphpath->font->reverseWinding)
    {
        dx = NEG_INT32(dx);
        dy = NEG_INT32(dy);
    }

    *x = *y = 0;

    if (!glyphpath->darken)
        return;

    glyphpath->callbacks->windingMomentum = ADD_INT32(glyphpath->callbacks->windingMomentum, cf2_getWindingMomentum(x1, y1, x2, y2));

    if (dx >= 0)
    {
        if (dy >= 0)
        {
            if (dx > MUL_INT32(2, dy))
            {
                *x = 0;
                *y = 0;
            }
            else if (dy > MUL_INT32(2, dx))
            {
                *x = glyphpath->xOffset;
                *y = glyphpath->yOffset;
            }
            else
            {
                *x = FT_MulFix(cf2_doubleToFixed(0.7), glyphpath->xOffset);
                *y = FT_MulFix(cf2_doubleToFixed(1.0 - 0.7), glyphpath->yOffset);
            }
        }
        else
        {
            if (dx > MUL_INT32(-2, dy))
            {
                *x = 0;
                *y = 0;
            }
            else if (NEG_INT32(dy) > MUL_INT32(2, dx))
            {
                *x = NEG_INT32(glyphpath->xOffset);
                *y = glyphpath->yOffset;
            }
            else
            {
                *x = FT_MulFix(cf2_doubleToFixed(-0.7), glyphpath->xOffset);
                *y = FT_MulFix(cf2_doubleToFixed(1.0 - 0.7), glyphpath->yOffset);
            }
        }
    }
    else
    {
        if (dy >= 0)
        {
            if (NEG_INT32(dx) > MUL_INT32(2, dy))
            {
                *x = 0;
                *y = MUL_INT32(2, glyphpath->yOffset);
            }
            else if (dy > MUL_INT32(-2, dx))
            {
                *x = glyphpath->xOffset;
                *y = glyphpath->yOffset;
            }
            else
            {
                *x = FT_MulFix(cf2_doubleToFixed(0.7), glyphpath->xOffset);
                *y = FT_MulFix(cf2_doubleToFixed(1.0 + 0.7), glyphpath->yOffset);
            }
        }
        else
        {
            if (NEG_INT32(dx) > MUL_INT32(-2, dy))
            {
                *x = 0;
                *y = MUL_INT32(2, glyphpath->yOffset);
            }
            else if (NEG_INT32(dy) > MUL_INT32(-2, dx))
            {
                *x = NEG_INT32(glyphpath->xOffset);
                *y = glyphpath->yOffset;
            }
            else
            {
                *x = FT_MulFix(cf2_doubleToFixed(-0.7), glyphpath->xOffset);
                *y = FT_MulFix(cf2_doubleToFixed(1.0 + 0.7), glyphpath->yOffset);
            }
        }
    }
}
