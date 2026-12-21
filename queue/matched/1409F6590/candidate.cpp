// FreeType's glyph builder close_contour (t1/cff builder): drops a contour that got no points, drops a last point
// that repeats the contour's first on-curve point, drops one-point contours, and records the contour's end point.
typedef short FT_Short;
typedef int FT_Int;
typedef int FT_Pos;   // long on Windows

struct FT_Vector_00000001409F3750
{
    FT_Pos x;   // 0x00
    FT_Pos y;   // 0x04
};

struct FT_Outline_00000001409F3750
{
    FT_Short n_contours;                        // 0x00
    FT_Short n_points;                          // 0x02
    FT_Vector_00000001409F3750* points;         // 0x08
    char* tags;                                 // 0x10
    FT_Short* contours;                         // 0x18
    int flags;                                  // 0x20
};

struct Builder_00000001409F3750
{
    void* memory;                               // 0x00
    void* face;                                 // 0x08
    void* glyph;                                // 0x10
    void* loader;                               // 0x18
    FT_Outline_00000001409F3750* base;          // 0x20
    FT_Outline_00000001409F3750* current;       // 0x28
};

namespace
{
// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x00000001409F3750
__declspec(noinline) void sub_00000001409F3750(Builder_00000001409F3750* builder)
{
    FT_Outline_00000001409F3750* outline = builder->current;
    FT_Int first;

    if (!outline)
        return;

    first = outline->n_contours <= 1 ? 0 : outline->contours[outline->n_contours - 2] + 1;

    /* in malformed fonts it can happen that a contour was started */
    /* but no points were added                                    */
    if (outline->n_contours && first == outline->n_points)
    {
        outline->n_contours--;
        return;
    }

    /* We must not include the last point in the path if it */
    /* is located on the first point.                       */
    if (outline->n_points > 1)
    {
        FT_Vector_00000001409F3750* p1 = outline->points + first;
        FT_Vector_00000001409F3750* p2 = outline->points + outline->n_points - 1;
        unsigned char* control = (unsigned char*)outline->tags + outline->n_points - 1;

        /* `delete' last point only if it coincides with the first    */
        /* point and if it is not a control point (which can happen). */
        if (p1->x == p2->x && p1->y == p2->y)
            if (*control == 1)
                outline->n_points--;
    }

    if (outline->n_contours > 0)
    {
        /* Don't add contours only consisting of one point, i.e., */
        /* check whether the first and the last point is the same. */
        if (first == outline->n_points - 1)
        {
            outline->n_contours--;
            outline->n_points--;
        }
        else
            outline->contours[outline->n_contours - 1] = (FT_Short)(outline->n_points - 1);
    }
}
}

struct BuilderEx_1409F6590 : Builder_00000001409F3750
{
    char unk0x30[0x28];
    bool b58;                               // 0x58
};

struct Glyph_1409F6590
{
    char unk0x00[0x38];
    BuilderEx_1409F6590* pInner;            // 0x38
};

// Closes the builder's current contour and clears its open flag.
// 0x00000001409F6590
void sub_00000001409F6590(Glyph_1409F6590* pThis)
{
    BuilderEx_1409F6590* pInner = pThis->pInner;
    sub_00000001409F3750(pInner);
    pInner->b58 = false;
}
